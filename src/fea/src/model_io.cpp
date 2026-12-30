#include <QFileInfo>
#include <QFileDialog>
#include <QThread>

#include <rml_file_utils.h>
#include <rgl_message_box.h>
#include <rbl_logger.h>
#include <rml_model.h>
#include <rml_model_msh.h>

#include "model_io.h"
#include "application.h"
#include "session.h"
#include "solver_manager.h"
#include "model.h"

ModelIO::ModelIO(ModelIOType type, const QString &fileName, Model *pModel)
{
    R_LOG_TRACE_IN;
    this->type = type;
    this->fileName = fileName;
    this->pModel = pModel;
    this->replaceModels = false;
    R_LOG_TRACE_OUT;
}

void ModelIO::setReplaceModels(bool replaceModels)
{
    this->replaceModels = replaceModels;
}

QString ModelIO::findNewModelName(const QString &fileName)
{
    R_LOG_TRACE_IN;
    QString modelBaseName = QFileInfo(fileName).baseName();
    QString modelName = modelBaseName;
    uint nTries = 2;
    while (Application::instance()->getSession()->findModelByName(modelName) != RConstants::eod)
    {
        modelName = modelBaseName + " [" + QString::number(nTries) + "]";
        nTries++;
    }
    R_LOG_TRACE_OUT;
    return modelName;
}

bool ModelIO::isInAppHomeDir(const QString &fileName)
{
    // Canonical paths resolve links, e.g. the container's Documents linking to the users Documents.
    QString appHomeDir = QFileInfo(RApplicationSettings::getAppHomeDir()).canonicalFilePath();
    QFileInfo dirInfo(QFileInfo(fileName).absolutePath());
    QString dirPath = dirInfo.exists() ? dirInfo.canonicalFilePath() : QDir::cleanPath(dirInfo.absoluteFilePath());
    return !appHomeDir.isEmpty() && (dirPath == appHomeDir || dirPath.startsWith(appHomeDir + "/"));
}

QString ModelIO::getModelSaveName(const ApplicationSettings *mainSettings, QWidget *parent, const Model &rModel, bool saveAs)
{
    R_LOG_TRACE_IN;
    QDir dataDir(mainSettings->getDataDir());
    QString binaryExtension = RModel::getDefaultFileExtension(true);
    QString asciiExtension = RModel::getDefaultFileExtension(false);
    QString jsonExtension = RModel::getJsonFileExtension();
    QString compressedExtension = RModel::getJsonFileExtension(true);
    QString jsonFilter = tr("JSON model files") + " (*." + jsonExtension + ")";
    QString compressedFilter = tr("Compressed JSON model files") + " (*." + compressedExtension + ")";
    QString fileName = RFileUtils::getFileNameWithOutTimeStep(rModel.getFileName());
    bool neverSaved = fileName.isEmpty();
    if (neverSaved)
    {
        // Without a file name the dialog would open in the directory the platform
        // remembers from its last use instead of the data directory.
        fileName = dataDir.filePath(rModel.getName() + "." + mainSettings->getModelFileExtension());
    }

    QString extension = RFileUtils::getExtension(fileName).toLower();

    // Dialog may change the file extension to the first one of the filter, therefore an opened Range model file
    // has its own extension first.
    bool binaryFirst = (extension == binaryExtension) || (extension != asciiExtension && mainSettings->getModelRangeBinary());
    QString rangeFilter = tr("Range model files") + " (*." + (binaryFirst ? binaryExtension : asciiExtension)
                        + " *." + (binaryFirst ? asciiExtension : binaryExtension) + ")";
    QString anyFilter = tr("Any files") + " (*)";
    QString dialogDesc = jsonFilter + ";;" + compressedFilter + ";;" + rangeFilter + ";;" + anyFilter;

    // Preselect filter of the offered file, so that the dialog does not change its extension.
    QString selectedFilter = anyFilter;
    if (extension == jsonExtension)
    {
        selectedFilter = jsonFilter;
    }
    else if (extension == compressedExtension)
    {
        selectedFilter = compressedFilter;
    }
    else if (extension == binaryExtension || extension == asciiExtension)
    {
        selectedFilter = rangeFilter;
    }

    const bool dialogUsed = saveAs || neverSaved;
    if (saveAs)
    {
        if (RApplicationSettings::isSandboxed() && !ModelIO::isInAppHomeDir(fileName))
        {
            // Sandboxed application may write outside of its container only to files
            // the user picked in this run, therefore offer the data directory instead
            // of the directory the model was opened from.
            fileName = dataDir.filePath(QFileInfo(fileName).fileName());
        }
        fileName = QFileDialog::getSaveFileName(parent,
                                                tr("Save model as"),
                                                fileName,
                                                dialogDesc,
                                                &selectedFilter);
    }
    else
    {
        if (neverSaved)
        {
            fileName = QFileDialog::getSaveFileName(parent,
                                                    tr("Save model"),
                                                    fileName,
                                                    dialogDesc,
                                                    &selectedFilter);
        }
    }

    if (dialogUsed && !fileName.isEmpty())
    {
        const QString correctFileName = ModelIO::correctExtension(fileName,extension == compressedExtension,selectedFilter == compressedFilter);
        // Dialog asked only about the file name it returned.
        if (correctFileName != fileName && RFileUtils::fileExists(correctFileName))
        {
            int response = RMessageBox::question(parent,
                                                 tr("Replace file"),
                                                 tr("File <b>%1</b> already exists. Do you want to replace it?")
                                                 .arg(correctFileName.toHtmlEscaped()));
            if (response != RMessageBox::Yes)
            {
                R_LOG_TRACE_OUT;
                return QString();
            }
        }
        fileName = correctFileName;
    }

    R_LOG_TRACE_OUT;
    return fileName;
}

QString ModelIO::correctExtension(const QString &fileName, bool offeredCompressed, bool selectedCompressed)
{
    const QString jsonExtension = "." + RModel::getJsonFileExtension(false);
    const QString compressedExtension = "." + RModel::getJsonFileExtension(true);

    if (selectedCompressed)
    {
        // Beam.gz
        const QString lastExtension(".gz");
        if (fileName.endsWith(lastExtension) && !fileName.endsWith(compressedExtension))
        {
            return fileName.chopped(lastExtension.size()) + compressedExtension;
        }
    }
    else if (offeredCompressed)
    {
        // Beam.json.json or Beam.json.rbm
        for (const QString &extension : {jsonExtension,
                                         "." + RModel::getDefaultFileExtension(true),
                                         "." + RModel::getDefaultFileExtension(false)})
        {
            if (fileName.endsWith(jsonExtension + extension))
            {
                return fileName.chopped(jsonExtension.size() + extension.size()) + extension;
            }
        }
    }
    return fileName;
}

void ModelIO::save(Model &rModel, const QString &fileName, bool writeRecordFile)
{
    R_LOG_TRACE_IN;
    RLogger::info("Saving model to file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        // Solver keeps layout of the file it reads. Whether the file is compressed is given by its extension.
        rModel.setJsonCompact(Application::instance()->getApplicationSettings()->getModelJsonLayout() != ApplicationSettings::ModelJsonLayout::Expanded);
        rModel.write(fileName,writeRecordFile);

        RLogger::unindent();
        RLogger::info("Model has been successfully saved to file \'%s\'.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to save model to file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

bool ModelIO::confirmFileVersion(const QString &fileName, QWidget *parent)
{
    R_LOG_TRACE_IN;
    RVersion fileVersion;
    try
    {
        fileVersion = RModel::readFileVersion(fileName);
    }
    catch (const RError &error)
    {
        // Loading the model reports the problem.
        RLogger::debug("Failed to read file version of \'%s\': %s\n",fileName.toUtf8().constData(),error.getMessage().toUtf8().constData());
        R_LOG_TRACE_OUT;
        return true;
    }

    if (!(fileVersion > RModel::version))
    {
        R_LOG_TRACE_OUT;
        return true;
    }

    int response = RMessageBox::question(parent,
                                         tr("Newer file format"),
                                         tr("Model file <b>%1</b> uses file format version <b>%2</b>, "
                                            "which is newer than the supported version <b>%3</b>.<br/>"
                                            "The model may not load correctly. Update the application to load it safely.<br/><br/>"
                                            "Do you really want to load it?")
                                         .arg(fileName.toHtmlEscaped(),fileVersion.toString(),RModel::version.toString()));
    bool accepted = (response == RMessageBox::Yes);
    if (!accepted)
    {
        RLogger::info("Loading of model file \'%s\' with newer file format version %s was cancelled.\n",
                      fileName.toUtf8().constData(),
                      fileVersion.toString().toUtf8().constData());
    }
    R_LOG_TRACE_OUT;
    return accepted;
}

void ModelIO::open(Model &rModel, const QString &fileName)
{
    R_LOG_TRACE_IN;
    RLogger::info("Loading model file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        rModel.read(fileName);

        RLogger::unindent();
        RLogger::info("Model has been successfully loaded from file \'%s\'.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to load model from file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::update(Model &rModel, const QString &fileName)
{
    R_LOG_TRACE_IN;
    RLogger::info("Updating model from file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        RModel tmpModel;

        tmpModel.read(fileName);

        rModel.update(tmpModel);

        RLogger::unindent();
        RLogger::info("Model has been successfully updated from file \'%s\'.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to update from file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::exportMsh(Model &rModel, const QString &fileName)
{
    R_LOG_TRACE_IN;
    RModelMsh modelMsh;
    rModel.exportTo(modelMsh);

    RLogger::info("Exporting MSH file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        modelMsh.write(fileName);

        RLogger::unindent();
        RLogger::info("MSH file \'%s\' has been successfully exported.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to export MSH file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::importMsh(Model &rModel, const QString &fileName)
{
    R_LOG_TRACE_IN;
    RModelMsh modelMsh;

    RLogger::info("Importing MSH file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        modelMsh.read(fileName);

        rModel = Model(modelMsh);

        RLogger::unindent();
        RLogger::info("MSH file \'%s\' has been successfully imported.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to import MSH file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::exportRaw(Model &rModel, const QString &fileName)
{
    R_LOG_TRACE_IN;
    RModelRaw modelRaw;
    rModel.exportTo(modelRaw);

    RLogger::info("Exporting RAW file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        modelRaw.write(fileName);

        RLogger::unindent();
        RLogger::info("RAW file \'%s\' has been successfully exported.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to export RAW file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::importRaw(Model &rModel, const QString &fileName)
{
    R_LOG_TRACE_IN;
    RModelRaw modelRaw;
    double tolerance = 0.0;

    RLogger::info("Importing RAW file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        modelRaw.read(fileName, tolerance);

        rModel = Model(modelRaw,ModelIO::findNewModelName(fileName).toUtf8().constData());

        RLogger::unindent();
        RLogger::info("RAW file \'%s\' has been successfully imported.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to import RAW file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::exportStl(Model &rModel, const QString &fileName, bool binary)
{
    R_LOG_TRACE_IN;
    RModelStl modelStl;
    rModel.exportTo(modelStl);

    RLogger::info("Exporting STL (%s) file \'%s\'.\n", binary?"binary":"ascii", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        modelStl.write(fileName,binary);

        RLogger::unindent();
        RLogger::info("STL (%s) file \'%s\' has been successfully exported.\n", binary?"binary":"ascii", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to export STL file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::importStl(Model &rModel, const QString &fileName)
{
    R_LOG_TRACE_IN;
    RModelStl modelStl;
    double tolerance = 0.0;

    RLogger::info("Importing STL file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        modelStl.read(fileName, tolerance);

        rModel = Model(modelStl);

        RLogger::unindent();
        RLogger::info("STL file \'%s\' has been successfully imported.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to import STL file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::exportStep(Model &rModel, const QString &fileName)
{
    R_LOG_TRACE_IN;
    RModelStep modelStep;
    rModel.exportTo(modelStep);

    RLogger::info("Exporting STEP file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        modelStep.write(fileName);

        RLogger::unindent();
        RLogger::info("STEP file \'%s\' has been successfully exported.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to export STEP file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::importStep(Model &rModel, const QString &fileName)
{
    R_LOG_TRACE_IN;
    RModelStep modelStep;

    RLogger::info("Importing STEP file \'%s\'.\n", fileName.toUtf8().constData());
    RLogger::indent();

    try
    {
        modelStep.read(fileName);

        rModel = Model(modelStep);

        RLogger::unindent();
        RLogger::info("STEP file \'%s\' has been successfully imported.\n", fileName.toUtf8().constData());
    }
    catch (const RError &error)
    {
        RLogger::unindent();
        RLogger::error("Failed to import STEP file \'%s\'.\n", fileName.toUtf8().constData());
        throw error;
    }
    R_LOG_TRACE_OUT;
}

void ModelIO::addToSession(Model &rModel)
{
    R_LOG_TRACE_IN;
    Session *pSession = Application::instance()->getSession();

    if (this->replaceModels)
    {
        // Models are closed from the main thread, the same way as when the session is closed.
        // It has to be finished before the new model is added, because its position is announced then.
        QMetaObject::invokeMethod(pSession,[pSession]()
        {
            if (SolverManager::getInstance().getNRunning() + SolverManager::getInstance().getNWaiting() > 0)
            {
                RLogger::warning("Models were not replaced because the solver is running.\n");
                return;
            }
            pSession->clear();
        },
        QThread::currentThread() == pSession->thread() ? Qt::DirectConnection : Qt::BlockingQueuedConnection);

        if (this->type == MODEL_IO_RAW_IMPORT)
        {
            // Name was chosen to differ from names of models which are closed now.
            rModel.setName(ModelIO::findNewModelName(this->fileName));
        }
    }
    pSession->addModel(rModel);
    R_LOG_TRACE_OUT;
}

int ModelIO::perform()
{
    R_LOG_TRACE_IN;
    try
    {
        if (this->type == MODEL_IO_ADD)
        {
            Application::instance()->getSession()->addModel(*this->pModel);
            Application::instance()->getSession()->setModelSelected(Application::instance()->getSession()->getNModels()-1,true);
            delete this->pModel;
        }
        else if (this->type == MODEL_IO_SAVE)
        {
            ModelIO::save((*this->pModel),this->fileName,true);
        }
        else if (this->type == MODEL_IO_OPEN)
        {
            Model model;
            ModelIO::open(model,this->fileName);
            this->addToSession(model);
        }
        else if (this->type == MODEL_IO_UPDATE)
        {
            uint updateModelID = Application::instance()->getSession()->findModelByPtr(this->pModel);
            if (updateModelID != RConstants::eod)
            {
                Application::instance()->getSession()->storeCurentModelVersion(updateModelID,tr("Update model from file"));
            }
            ModelIO::update((*this->pModel),this->fileName);
            if (updateModelID != RConstants::eod)
            {
                Application::instance()->getSession()->setModelChanged(updateModelID);
            }
        }
        else if (this->type == MODEL_IO_MSH_EXPORT)
        {
            ModelIO::exportMsh((*this->pModel),this->fileName);
        }
        else if (this->type == MODEL_IO_MSH_IMPORT)
        {
            Model model;
            ModelIO::importMsh(model,this->fileName);
            this->addToSession(model);
        }
        else if (this->type == MODEL_IO_RAW_EXPORT)
        {
            ModelIO::exportRaw((*this->pModel),this->fileName);
        }
        else if (this->type == MODEL_IO_RAW_IMPORT)
        {
            Model model;
            ModelIO::importRaw(model,this->fileName);
            this->addToSession(model);
        }
        else if (this->type == MODEL_IO_STL_ASCII_EXPORT)
        {
            ModelIO::exportStl((*this->pModel),this->fileName,false);
        }
        else if (this->type == MODEL_IO_STL_BINARY_EXPORT)
        {
            ModelIO::exportStl((*this->pModel),this->fileName);
        }
        else if (this->type == MODEL_IO_STL_IMPORT)
        {
            Model model;
            ModelIO::importStl(model,this->fileName);
            this->addToSession(model);
        }
        else if (this->type == MODEL_IO_STEP_EXPORT)
        {
            ModelIO::exportStep((*this->pModel),this->fileName);
        }
        else if (this->type == MODEL_IO_STEP_IMPORT)
        {
            Model model;
            ModelIO::importStep(model,this->fileName);
            this->addToSession(model);
        }
    }
    catch (const RError &error)
    {
        RLogger::error("%s File: '%s'\n",
                       error.getMessage().toUtf8().constData(),
                       fileName.toUtf8().constData());
        R_LOG_TRACE_RETURN(1);
    }
    R_LOG_TRACE_RETURN(0);
}
