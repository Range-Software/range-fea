#include <QFileInfo>

#include <rml_file_utils.h>
#include <rbl_logger.h>
#include <rbl_error.h>

#include "model_io.h"
#include "solver_task.h"
#include "application.h"
#include "session.h"
#include "model.h"

SolverTask::SolverTask(const ApplicationSettings *applicationSettings, uint modelID)
    : applicationSettings{applicationSettings}
    , pModel{Application::instance()->getSession()->getModelWeakPtr(modelID)}
    , solverProcess{nullptr}
    , stopRequested{false}
{
    this->taskID.generate();
    this->solverExecutable = applicationSettings->getSolverPath();

    const Model &rModel = Application::instance()->getSession()->getModel(modelID);

    QFileInfo modelFileInfo(rModel.getFileName());

    this->modelFileName = modelFileInfo.absoluteFilePath();
    this->logFileName = rModel.buildTmpFileName("log",this->taskID.toString());
    this->convergenceFileName = rModel.buildTmpFileName("cvg",this->taskID.toString());
    this->monitoringFileName = rModel.buildTmpFileName("mon",this->taskID.toString());

    this->solverArguments.append("--log-file=" + this->logFileName);
    this->solverArguments.append("--convergence-file=" + this->convergenceFileName);
    this->solverArguments.append("--monitoring-file=" + this->monitoringFileName);
    this->solverArguments.append("--nthreads=" + QString::number(this->applicationSettings->getNThreads()));
    this->solverArguments.append("--task-id=" + this->taskID.toString());
    this->solverArguments.append(this->modelFileName);
}

uint SolverTask::getModelID() const
{
    std::shared_ptr<Model> pLockedModel = this->pModel.lock();
    return pLockedModel ? Application::instance()->getSession()->findModelByPtr(pLockedModel.get()) : RConstants::eod;
}

const SolverTaskID &SolverTask::getTaskID() const
{
    return this->taskID;
}

SolverTaskID &SolverTask::getTaskID()
{
    return this->taskID;
}

const QString SolverTask::getStopCommand() const
{
    return QString(this->taskID.toString() + ":STOP");
}

void SolverTask::stop()
{
    // QProcess may be used only from the thread it was created in, therefore
    // the command is written to the solver from perform().
    this->stopRequested = true;
}

void SolverTask::kill()
{
    RLogger::info("Killing solver task (#%s).\n",this->taskID.toString().toUtf8().constData());
    this->solverProcess->kill();
}

const QString &SolverTask::getLogFileName() const
{
    return this->logFileName;
}

QString SolverTask::getCommandLine() const
{
    QString cmdLine = this->solverExecutable;
    for (int i=0;i<this->solverArguments.size();i++)
    {
        cmdLine += QString(" \"") + this->solverArguments.at(i) + QString("\"");
    }
    return cmdLine;
}

int SolverTask::perform()
{
    try
    {
        RLogger::info("Solver task (#%s) - Begin\n",this->taskID.toString().toUtf8().constData());
        RLogger::indent();

        // Model is held only while it is being used, so that it can be closed while the solver is running.
        std::shared_ptr<Model> pLockedModel = this->pModel.lock();
        if (!pLockedModel)
        {
            throw RError(RError::Type::Application,R_ERROR_REF,"Solver was not started because the model has been closed.");
        }

        pLockedModel->storeCurentVersion(this->applicationSettings->getNHistoryRecords(),tr("Execute solver task"));

        QString modelFileName(RFileUtils::getFileNameWithOutTimeStep(pLockedModel->getFileName()));

        // Save model first.
        try
        {
            emit this->isBlocking(true);
            ModelIO::save(*pLockedModel,modelFileName,false);
            emit this->isBlocking(false);
        }
        catch (const RError &error)
        {
            RLogger::error("%s File: '%s'\n",error.getMessage().toUtf8().constData(),modelFileName.toUtf8().constData());
            emit this->isBlocking(false);
            throw RError(RError::Type::Application,R_ERROR_REF,"Failed to start the solver because model could not be saved.");
        }

        pLockedModel.reset();

        // Execute solver
        QString cmdLine = this->getCommandLine();

        RLogger::info("Executing \'%s\'\n",cmdLine.toUtf8().constData());

        this->solverProcess = new QProcess;

        QObject::connect(this->solverProcess,&QProcess::readyReadStandardOutput,this,&SolverTask::onProcessReadyReadStandardOutput,Qt::DirectConnection);
        QObject::connect(this->solverProcess,&QProcess::readyReadStandardError,this,&SolverTask::onProcessReadyReadStandardError,Qt::DirectConnection);

        this->solverProcess->start(this->solverExecutable,this->solverArguments);

        // Commands are sent to the solver through its standard input.
        bool finished = false;
        while (!(finished = this->solverProcess->waitForFinished(100)) && this->solverProcess->state() != QProcess::NotRunning)
        {
            if (this->stopRequested.exchange(false))
            {
                QString command = this->getStopCommand();
                RLogger::info("Sending command: %s\n",command.toUtf8().constData());
                this->solverProcess->write(command.toUtf8() + "\n");
            }
        }

        if (!finished || this->solverProcess->exitCode() != 0)
        {
            RLogger::warning("Command \'%s\' failed with exit code = %d.\n",cmdLine.toUtf8().constData(),this->solverProcess->exitCode());

            throw RError(RError::Type::Application,R_ERROR_REF,"Solver execution failed.");
        }

        this->solverProcess->deleteLater();

        RLogger::info("Command \'%s\' succesfully finished.\n",cmdLine.toUtf8().constData());

        // Update model.
        pLockedModel = this->pModel.lock();
        if (!pLockedModel)
        {
            RLogger::unindent();
            RLogger::warning("Results of the solver task (#%s) were not loaded because the model has been closed. File: \'%s\'\n",
                             this->taskID.toString().toUtf8().constData(),
                             modelFileName.toUtf8().constData());
            return 0;
        }

        try
        {
            emit this->isBlocking(true);
            ModelIO::update(*pLockedModel,modelFileName);
            emit this->isBlocking(false);
        }
        catch (const RError &error)
        {
            RLogger::error("%s File: '%s'\n",error.getMessage().toUtf8().constData(),modelFileName.toUtf8().constData());
            emit this->isBlocking(false);
            throw RError(RError::Type::Application,R_ERROR_REF,"Failed to finish the solver because model could not be opened.");
        }

        RLogger::unindent();
        RLogger::info("Solver task (#%s) - End\n",this->taskID.toString().toUtf8().constData());

        // Position of the model is found in the main thread, where models are closed, so that it is still valid when used.
        Session *pSession = Application::instance()->getSession();
        QMetaObject::invokeMethod(pSession,[pSession,pChangedModel = this->pModel]()
        {
            std::shared_ptr<Model> pLockedModel = pChangedModel.lock();
            uint modelID = pLockedModel ? pSession->findModelByPtr(pLockedModel.get()) : RConstants::eod;
            if (modelID != RConstants::eod)
            {
                pSession->setModelChanged(modelID);
            }
        },
        Qt::QueuedConnection);
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Solver task (#%s) failed: %s\n",this->taskID.toString().toUtf8().constData(),error.getMessage().toUtf8().constData());
        return 1;
    }
    return 0;
}

void SolverTask::onProcessReadyReadStandardOutput()
{
    emit this->readyReadStandardOutput(this->solverProcess->readAllStandardOutput());
}

void SolverTask::onProcessReadyReadStandardError()
{
    emit this->readyReadStandardError(this->solverProcess->readAllStandardError());
}
