#include <omp.h>

#include <QApplication>
#include <QDir>

#include <rbl_logger.h>
#include <rbl_job.h>
#include <rbl_job_settings.h>

#include <rml_element.h>

#include "application_settings.h"

const QString ApplicationSettings::sessionFileNameKey = "session/fileName";
const QString ApplicationSettings::nThreadsKey = "application/nThreads";
const QString ApplicationSettings::nHistoryRecordsKey = "application/nHistoryRecords";
const QString ApplicationSettings::processOutputMaxLinesKey = "application/processOutputMaxLines";
const QString ApplicationSettings::applicationOutputMaxLinesKey = "application/applicationOutputMaxLines";
const QString ApplicationSettings::solverPathKey = "application/solverPath";
const QString ApplicationSettings::renderBackendKey = "application/renderBackend";
const QString ApplicationSettings::rhiApiKey = "application/rhiApi";
const QString ApplicationSettings::problemSelectorTileViewKey = "application/problemSelectorTileView";
const QString ApplicationSettings::resultsRangeFineAdjustKey = "application/resultsRangeFineAdjust";
const QString ApplicationSettings::resultsScaleFineAdjustKey = "application/resultsScaleFineAdjust";
const QString ApplicationSettings::sliverAngleKey = "application/sliverAngle";

ApplicationSettings::ApplicationSettings(QObject *parent)
    : RApplicationSettings{parent}
{
}

QString ApplicationSettings::getMaterialsDir() const
{
    return RApplicationSettings::getDir(this->getAppHomeDir(),"materials");
}

QString ApplicationSettings::getSessionDir() const
{
    return RApplicationSettings::getDir(this->getAppHomeDir(),"session");
}

QString ApplicationSettings::getSessionFileName() const
{
    return this->value(ApplicationSettings::sessionFileNameKey).toString();
}

QString ApplicationSettings::getSolverPath() const
{
    return this->value(ApplicationSettings::solverPathKey,ApplicationSettings::getDefaultSolverPath()).toString();
}

void ApplicationSettings::setSolverPath(const QString &rangeSolverPath)
{
    this->setValue(ApplicationSettings::solverPathKey, rangeSolverPath);
}

uint ApplicationSettings::getNThreads() const
{
    return this->value(ApplicationSettings::nThreadsKey,ApplicationSettings::getDefaultNThreads()).toUInt();
}

void ApplicationSettings::setNThreads(uint nCPUs)
{
    uint defaultNCPUs = ApplicationSettings::getDefaultNThreads();
    uint nThreads = (nCPUs < 1 || nCPUs > defaultNCPUs) ? defaultNCPUs : nCPUs;

    this->setValue(ApplicationSettings::nThreadsKey, nThreads);

    RJobSettings defaultJobSettings = RJob::getDefaultJobSettings();
    defaultJobSettings.setNOmpThreads(nThreads);
    RJob::setDefaultJobSettings(defaultJobSettings);
}

uint ApplicationSettings::getNHistoryRecords() const
{
    return this->value(ApplicationSettings::nHistoryRecordsKey,ApplicationSettings::getDefaultNHistoryRecords()).toUInt();
}

void ApplicationSettings::setNHistoryRecords(uint nHistoryRecords)
{
    bool changed = false;
    nHistoryRecords = nHistoryRecords > 0 ? nHistoryRecords : 1;
    if (this->getNHistoryRecords() != nHistoryRecords)
    {
        changed = true;
    }

    this->setValue(ApplicationSettings::nHistoryRecordsKey, nHistoryRecords);

    if (changed)
    {
        emit this->nHistoryRecordsChanged(nHistoryRecords);
    }
}

uint ApplicationSettings::getProcessOutputMaxLines() const
{
    return this->value(ApplicationSettings::processOutputMaxLinesKey,ApplicationSettings::getDefaultProcessOutputMaxLines()).toUInt();
}

void ApplicationSettings::setProcessOutputMaxLines(uint processOutputMaxLines)
{
    this->setValue(ApplicationSettings::processOutputMaxLinesKey, processOutputMaxLines);
}

uint ApplicationSettings::getApplicationOutputMaxLines() const
{
    return this->value(ApplicationSettings::applicationOutputMaxLinesKey,ApplicationSettings::getDefaultApplicationOutputMaxLines()).toUInt();
}

void ApplicationSettings::setApplicationOutputMaxLines(uint applicationOutputMaxLines)
{
    this->setValue(ApplicationSettings::applicationOutputMaxLinesKey, applicationOutputMaxLines);
}

RenderBackend::Type ApplicationSettings::getRenderBackend() const
{
    // Stored by name so the settings file stays readable and survives reordering
    // of the enum.  Anything unrecognised falls back to the default.
    const QString name(this->value(ApplicationSettings::renderBackendKey,
                                   RenderBackend::toString(ApplicationSettings::getDefaultRenderBackend())).toString());

    bool isOk = false;
    RenderBackend::Type renderBackend = RenderBackend::typeFromString(name, &isOk);

    return isOk ? renderBackend : ApplicationSettings::getDefaultRenderBackend();
}

void ApplicationSettings::setRenderBackend(RenderBackend::Type renderBackend)
{
    if (this->getRenderBackend() == renderBackend)
    {
        return;
    }

    this->setValue(ApplicationSettings::renderBackendKey, RenderBackend::toString(renderBackend));

    emit this->renderBackendChanged(renderBackend);
}

RenderBackend::RhiApi ApplicationSettings::getRhiApi() const
{
    const QString name(this->value(ApplicationSettings::rhiApiKey,
                                   RenderBackend::toString(ApplicationSettings::getDefaultRhiApi())).toString());

    bool isOk = false;
    RenderBackend::RhiApi rhiApi = RenderBackend::rhiApiFromString(name, &isOk);

    return isOk ? rhiApi : ApplicationSettings::getDefaultRhiApi();
}

void ApplicationSettings::setRhiApi(RenderBackend::RhiApi rhiApi)
{
    if (this->getRhiApi() == rhiApi)
    {
        return;
    }

    this->setValue(ApplicationSettings::rhiApiKey, RenderBackend::toString(rhiApi));

    emit this->rhiApiChanged(rhiApi);
}

bool ApplicationSettings::getProblemSelectorTileView() const
{
    return this->value(ApplicationSettings::problemSelectorTileViewKey,true).toBool();
}

void ApplicationSettings::setProblemSelectorTileView(bool tileView)
{
    this->setValue(ApplicationSettings::problemSelectorTileViewKey,tileView);
}

bool ApplicationSettings::getResultsRangeFineAdjust() const
{
    return this->value(ApplicationSettings::resultsRangeFineAdjustKey,false).toBool();
}

void ApplicationSettings::setResultsRangeFineAdjust(bool expanded)
{
    this->setValue(ApplicationSettings::resultsRangeFineAdjustKey,expanded);
}

bool ApplicationSettings::getResultsScaleFineAdjust() const
{
    return this->value(ApplicationSettings::resultsScaleFineAdjustKey,false).toBool();
}

void ApplicationSettings::setResultsScaleFineAdjust(bool expanded)
{
    this->setValue(ApplicationSettings::resultsScaleFineAdjustKey,expanded);
}

double ApplicationSettings::getSliverAngle() const
{
    return this->value(ApplicationSettings::sliverAngleKey,ApplicationSettings::getDefaultSliverAngle()).toDouble();
}

void ApplicationSettings::setSliverAngle(double sliverAngle)
{
    if (this->getSliverAngle() == sliverAngle)
    {
        return;
    }

    this->setValue(ApplicationSettings::sliverAngleKey,sliverAngle);

    emit this->sliverAngleChanged(sliverAngle);
}

uint ApplicationSettings::getMaxThreads()
{
    return uint(omp_get_num_procs());
}

QString ApplicationSettings::getDefaultSolverPath()
{
    QString baseName("fea-solver");
#ifdef DEBUG
    baseName += ("_debug");
#endif
#ifdef Q_OS_WIN
    baseName += (".exe");
#endif
    return QDir(QApplication::applicationDirPath()).filePath(baseName);
}

uint ApplicationSettings::getDefaultNThreads()
{
    uint maxThreads = ApplicationSettings::getMaxThreads();
    if (maxThreads > 1)
    {
        maxThreads--;
    }
    return maxThreads;
}

uint ApplicationSettings::getDefaultNHistoryRecords()
{
    return 3;
}

uint ApplicationSettings::getDefaultProcessOutputMaxLines()
{
    return 1000;
}

uint ApplicationSettings::getDefaultApplicationOutputMaxLines()
{
    return 1000;
}

RenderBackend::Type ApplicationSettings::getDefaultRenderBackend()
{
    return RenderBackend::Type::OpenGL;
}

RenderBackend::RhiApi ApplicationSettings::getDefaultRhiApi()
{
    return RenderBackend::RhiApi::Auto;
}

double ApplicationSettings::getDefaultSliverAngle()
{
    return RElement::DefaultSliverAngle;
}
