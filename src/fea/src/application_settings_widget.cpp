#include <QVBoxLayout>

#include <rml_model.h>

#include "application_settings_widget.h"
#include "render_backend.h"

ApplicationSettingsWidget::ApplicationSettingsWidget(ApplicationSettings *applicationSettings, QWidget *parent)
    : RApplicationSettingsWidget{applicationSettings,parent}
    , applicationSettings{applicationSettings}
{
    QWidget *generalWidget = this->createGeneralTab();
    this->addPage(generalWidget,tr("Application"));
}

QWidget *ApplicationSettingsWidget::createGeneralTab()
{
    QWidget *widget = new QWidget;

    QGridLayout *layout = new QGridLayout;
    layout->setContentsMargins(0,0,0,0);
    widget->setLayout(layout);

    this->solverFileChooserButton = new RFileChooserButton(tr("Solver executable") + ":",
                                                           RFileChooserButton::OpenFile,
                                                           tr("Select Range solver executable"),
                                                           this->applicationSettings->getSolverPath(),
                                                           tr("All files") + " (*)");
    layout->addWidget(this->solverFileChooserButton,0,0,1,2);

    QLabel *ncpusLabel = new QLabel(tr("Number of threads") + ":");
    layout->addWidget(ncpusLabel,1,0,1,1);

    this->nThreadsSpin = new QSpinBox;
    this->nThreadsSpin->setRange(1,ApplicationSettings::getMaxThreads());
    this->nThreadsSpin->setValue(this->applicationSettings->getNThreads());
    this->nThreadsSpin->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
    layout->addWidget(this->nThreadsSpin,1,1,1,1);

    QLabel *nHistoryRecordsLabel = new QLabel(tr("Number of history (undo) records") + ":");
    layout->addWidget(nHistoryRecordsLabel,2,0,1,1);

    this->nHistoryRecordsSpin = new QSpinBox;
    this->nHistoryRecordsSpin->setRange(1,INT_MAX);
    this->nHistoryRecordsSpin->setValue(this->applicationSettings->getNHistoryRecords());
    this->nHistoryRecordsSpin->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
    layout->addWidget(this->nHistoryRecordsSpin,2,1,1,1);

    QLabel *sliverAngleLabel = new QLabel(tr("Highlight sliver elements below angle") + ":");
    layout->addWidget(sliverAngleLabel,3,0,1,1);

    this->sliverAngleSpin = new QDoubleSpinBox;
    this->sliverAngleSpin->setRange(0.0,60.0);
    this->sliverAngleSpin->setDecimals(2);
    this->sliverAngleSpin->setSingleStep(1.0);
    this->sliverAngleSpin->setSuffix(QString(" %1").arg(QChar(0x00B0)));
    this->sliverAngleSpin->setValue(this->applicationSettings->getSliverAngle());
    // Do not search for slivers in all models on every key stroke.
    this->sliverAngleSpin->setKeyboardTracking(false);
    this->sliverAngleSpin->setToolTip(tr("Elements with smallest angle below this value are highlighted as slivers in the model."));
    this->sliverAngleSpin->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
    layout->addWidget(this->sliverAngleSpin,3,1,1,1);

    QLabel *modelFormatLabel = new QLabel(tr("Default model file format") + ":");
    layout->addWidget(modelFormatLabel,4,0,1,1);

    const QString jsonExtension("*." + RModel::getJsonFileExtension());
    const QString compressedExtension("*." + RModel::getJsonFileExtension(true));
    const QString binaryExtension("*." + RModel::getDefaultFileExtension(true));
    const QString asciiExtension("*." + RModel::getDefaultFileExtension(false));

    this->modelFormatCombo = new QComboBox;
    this->modelFormatCombo->addItem("JSON (" + jsonExtension + ", " + compressedExtension + ")",int(ApplicationSettings::ModelFormat::Json));
    this->modelFormatCombo->addItem("Range (" + binaryExtension + ", " + asciiExtension + ")",int(ApplicationSettings::ModelFormat::Range));
    ApplicationSettingsWidget::selectComboValue(this->modelFormatCombo,int(this->applicationSettings->getModelFormat()));
    this->modelFormatCombo->setToolTip(tr("Format in which new models are saved. Models opened from a file keep their format."));
    this->modelFormatCombo->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
    layout->addWidget(this->modelFormatCombo,4,1,1,1);

    QLabel *modelJsonLayoutLabel = new QLabel(tr("JSON file layout") + ":");
    layout->addWidget(modelJsonLayoutLabel,5,0,1,1);

    this->modelJsonLayoutCombo = new QComboBox;
    this->modelJsonLayoutCombo->addItem(tr("Compact"),int(ApplicationSettings::ModelJsonLayout::Compact));
    this->modelJsonLayoutCombo->addItem(tr("Expanded"),int(ApplicationSettings::ModelJsonLayout::Expanded));
    this->modelJsonLayoutCombo->addItem(tr("Compressed") + " (" + compressedExtension + ")",int(ApplicationSettings::ModelJsonLayout::Compressed));
    ApplicationSettingsWidget::selectComboValue(this->modelJsonLayoutCombo,int(this->applicationSettings->getModelJsonLayout()));
    this->modelJsonLayoutCombo->setToolTip(tr("Compact files are smaller, expanded files have indentation and line breaks and are easier to read. This applies to all JSON model files when they are saved. Compressed files are the smallest. They are offered for new models, models opened from a file keep its type."));
    this->modelJsonLayoutCombo->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
    layout->addWidget(this->modelJsonLayoutCombo,5,1,1,1);

    QLabel *modelRangeBinaryLabel = new QLabel(tr("Range file type") + ":");
    layout->addWidget(modelRangeBinaryLabel,6,0,1,1);

    this->modelRangeBinaryCombo = new QComboBox;
    this->modelRangeBinaryCombo->addItem(tr("Binary") + " (" + binaryExtension + ")",int(true));
    this->modelRangeBinaryCombo->addItem("ASCII (" + asciiExtension + ")",int(false));
    ApplicationSettingsWidget::selectComboValue(this->modelRangeBinaryCombo,int(this->applicationSettings->getModelRangeBinary()));
    this->modelRangeBinaryCombo->setToolTip(tr("Type offered when a model is saved to a Range model file. Binary files are smaller and faster."));
    this->modelRangeBinaryCombo->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
    layout->addWidget(this->modelRangeBinaryCombo,6,1,1,1);

    this->updateModelFormatOptions();

    QLabel *renderBackendLabel = new QLabel(tr("Rendering backend") + ":");
    layout->addWidget(renderBackendLabel,7,0,1,1);

    this->renderBackendCombo = new QComboBox;
    foreach (RenderBackend::Type renderBackend, RenderBackend::getTypes())
    {
        this->renderBackendCombo->addItem(RenderBackend::toDisplayString(renderBackend),int(renderBackend));
    }
    ApplicationSettingsWidget::selectComboValue(this->renderBackendCombo,int(this->applicationSettings->getRenderBackend()));
    this->renderBackendCombo->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
    layout->addWidget(this->renderBackendCombo,7,1,1,1);

    QLabel *rhiApiLabel = new QLabel(tr("Graphics API") + ":");
    layout->addWidget(rhiApiLabel,8,0,1,1);

    this->rhiApiCombo = new QComboBox;
    foreach (RenderBackend::RhiApi rhiApi, RenderBackend::getAvailableRhiApis())
    {
        this->rhiApiCombo->addItem(RenderBackend::toDisplayString(rhiApi),int(rhiApi));
    }
    ApplicationSettingsWidget::selectComboValue(this->rhiApiCombo,int(this->applicationSettings->getRhiApi()));
    this->rhiApiCombo->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
    // The graphics API only matters for the QRhi backend.
    this->rhiApiCombo->setEnabled(this->applicationSettings->getRenderBackend() == RenderBackend::Type::Rhi);
    layout->addWidget(this->rhiApiCombo,8,1,1,1);

    QLabel *renderBackendNoteLabel = new QLabel(tr("The rendering backend is applied the next time the application starts."));
    renderBackendNoteLabel->setWordWrap(true);
    renderBackendNoteLabel->setEnabled(false);
    layout->addWidget(renderBackendNoteLabel,9,0,1,2);

    QWidget *spacer = new QWidget();
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    layout->addWidget(spacer,10,0,1,2);

    QObject::connect(this->solverFileChooserButton,&RFileChooserButton::fileNameChanged,this,&ApplicationSettingsWidget::onSolverPathChanged);
    QObject::connect(this->nThreadsSpin,&QSpinBox::valueChanged,this,&ApplicationSettingsWidget::onNThreadsChanged);
    QObject::connect(this->nHistoryRecordsSpin,&QSpinBox::valueChanged,this,&ApplicationSettingsWidget::onNHistoryRecordsChanged);
    QObject::connect(this->sliverAngleSpin,&QDoubleSpinBox::valueChanged,this,&ApplicationSettingsWidget::onSliverAngleChanged);
    QObject::connect(this->modelFormatCombo,&QComboBox::currentIndexChanged,this,&ApplicationSettingsWidget::onModelFormatChanged);
    QObject::connect(this->modelJsonLayoutCombo,&QComboBox::currentIndexChanged,this,&ApplicationSettingsWidget::onModelJsonLayoutChanged);
    QObject::connect(this->modelRangeBinaryCombo,&QComboBox::currentIndexChanged,this,&ApplicationSettingsWidget::onModelRangeBinaryChanged);
    QObject::connect(this->renderBackendCombo,&QComboBox::currentIndexChanged,this,&ApplicationSettingsWidget::onRenderBackendChanged);
    QObject::connect(this->rhiApiCombo,&QComboBox::currentIndexChanged,this,&ApplicationSettingsWidget::onRhiApiChanged);

    return widget;
}

void ApplicationSettingsWidget::updateModelFormatOptions()
{
    const bool isJson = (this->applicationSettings->getModelFormat() == ApplicationSettings::ModelFormat::Json);

    this->modelJsonLayoutCombo->setEnabled(isJson);
    this->modelRangeBinaryCombo->setEnabled(!isJson);
}

void ApplicationSettingsWidget::selectComboValue(QComboBox *comboBox, int value)
{
    const int index = comboBox->findData(value);
    if (index >= 0)
    {
        comboBox->setCurrentIndex(index);
    }
}

void ApplicationSettingsWidget::setDefaultValues()
{
    this->RApplicationSettingsWidget::setDefaultValues();

    this->solverFileChooserButton->setFileName(ApplicationSettings::getDefaultSolverPath());
    this->nThreadsSpin->setValue(ApplicationSettings::getDefaultNThreads());
    this->nHistoryRecordsSpin->setValue(ApplicationSettings::getDefaultNHistoryRecords());
    this->sliverAngleSpin->setValue(ApplicationSettings::getDefaultSliverAngle());
    ApplicationSettingsWidget::selectComboValue(this->modelFormatCombo,int(ApplicationSettings::getDefaultModelFormat()));
    ApplicationSettingsWidget::selectComboValue(this->modelJsonLayoutCombo,int(ApplicationSettings::getDefaultModelJsonLayout()));
    ApplicationSettingsWidget::selectComboValue(this->modelRangeBinaryCombo,int(ApplicationSettings::getDefaultModelRangeBinary()));
    ApplicationSettingsWidget::selectComboValue(this->renderBackendCombo,int(ApplicationSettings::getDefaultRenderBackend()));
    ApplicationSettingsWidget::selectComboValue(this->rhiApiCombo,int(ApplicationSettings::getDefaultRhiApi()));
}

void ApplicationSettingsWidget::onSolverPathChanged(const QString &solverPath)
{
    this->applicationSettings->setSolverPath(solverPath);
}

void ApplicationSettingsWidget::onNThreadsChanged(int nThreads)
{
    this->applicationSettings->setNThreads(nThreads);
}

void ApplicationSettingsWidget::onNHistoryRecordsChanged(int nHistoryRecords)
{
    this->applicationSettings->setNHistoryRecords(nHistoryRecords);
}

void ApplicationSettingsWidget::onRenderBackendChanged(int index)
{
    if (index < 0)
    {
        return;
    }

    RenderBackend::Type renderBackend = RenderBackend::Type(this->renderBackendCombo->itemData(index).toInt());

    this->applicationSettings->setRenderBackend(renderBackend);
    this->rhiApiCombo->setEnabled(renderBackend == RenderBackend::Type::Rhi);
}

void ApplicationSettingsWidget::onRhiApiChanged(int index)
{
    if (index < 0)
    {
        return;
    }

    this->applicationSettings->setRhiApi(RenderBackend::RhiApi(this->rhiApiCombo->itemData(index).toInt()));
}


void ApplicationSettingsWidget::onSliverAngleChanged(double sliverAngle)
{
    this->applicationSettings->setSliverAngle(sliverAngle);
}

void ApplicationSettingsWidget::onModelFormatChanged(int index)
{
    if (index < 0)
    {
        return;
    }

    this->applicationSettings->setModelFormat(ApplicationSettings::ModelFormat(this->modelFormatCombo->itemData(index).toInt()));
    this->updateModelFormatOptions();
}

void ApplicationSettingsWidget::onModelJsonLayoutChanged(int index)
{
    if (index < 0)
    {
        return;
    }

    this->applicationSettings->setModelJsonLayout(ApplicationSettings::ModelJsonLayout(this->modelJsonLayoutCombo->itemData(index).toInt()));
}

void ApplicationSettingsWidget::onModelRangeBinaryChanged(int index)
{
    if (index < 0)
    {
        return;
    }

    this->applicationSettings->setModelRangeBinary(this->modelRangeBinaryCombo->itemData(index).toInt() != 0);
}
