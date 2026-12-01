#include <QVBoxLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QDialogButtonBox>

#include <rgl_icon.h>

#include "screenshot_options_dialog.h"

ScreenShotOptionsDialog::ScreenShotOptionsDialog(const ScreenShotOptions &options, QWidget *parent)
    : QDialog{parent}
{
    QIcon cancelIcon = RIcon::fromFile(":/icons/action/pixmaps/range-cancel.svg");
    QIcon okIcon = RIcon::fromFile(":/icons/action/pixmaps/range-ok.svg");

    this->setWindowTitle(tr("Screenshot"));

    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout(mainLayout);

    QGroupBox *removeGroup = new QGroupBox(tr("Remove from screenshot"));
    mainLayout->addWidget(removeGroup);

    QVBoxLayout *removeLayout = new QVBoxLayout;
    removeGroup->setLayout(removeLayout);

    this->removeBackgroundCheck = new QCheckBox(tr("Background (transparent image)"));
    this->removeBackgroundCheck->setChecked(options.removeBackground);
    this->removeBackgroundCheck->setToolTip(tr("Formats without transparency, such as JPEG, store the removed background as black."));
    removeLayout->addWidget(this->removeBackgroundCheck);

    this->removeInfoBoxesCheck = new QCheckBox(tr("Information boxes"));
    this->removeInfoBoxesCheck->setChecked(options.removeInfoBoxes);
    removeLayout->addWidget(this->removeInfoBoxesCheck);

    this->removeValueRangesCheck = new QCheckBox(tr("Results value ranges"));
    this->removeValueRangesCheck->setChecked(options.removeValueRanges);
    removeLayout->addWidget(this->removeValueRangesCheck);

    this->removeLocalAxisCheck = new QCheckBox(tr("Local axis"));
    this->removeLocalAxisCheck->setChecked(options.removeLocalAxis);
    removeLayout->addWidget(this->removeLocalAxisCheck);

    this->removeGlobalAxisCheck = new QCheckBox(tr("Global axis"));
    this->removeGlobalAxisCheck->setChecked(options.removeGlobalAxis);
    removeLayout->addWidget(this->removeGlobalAxisCheck);

    this->removeModelDimensionsCheck = new QCheckBox(tr("Model dimensions"));
    this->removeModelDimensionsCheck->setChecked(options.removeModelDimensions);
    removeLayout->addWidget(this->removeModelDimensionsCheck);

    this->cropToContentCheck = new QCheckBox(tr("Crop transparent area"));
    this->cropToContentCheck->setChecked(options.cropToContent);
    this->cropToContentCheck->setEnabled(options.removeBackground);
    this->cropToContentCheck->setToolTip(tr("Crop the image to the smallest size that keeps everything except the transparent background."));
    mainLayout->addWidget(this->cropToContentCheck);

    QObject::connect(this->removeBackgroundCheck,&QCheckBox::toggled,this->cropToContentCheck,&QCheckBox::setEnabled);

    mainLayout->addStretch(1);

    QDialogButtonBox *buttonBox = new QDialogButtonBox;
    mainLayout->addWidget(buttonBox);

    QPushButton *cancelButton = new QPushButton(cancelIcon, tr("Cancel"));
    buttonBox->addButton(cancelButton,QDialogButtonBox::RejectRole);

    QPushButton *okButton = new QPushButton(okIcon, tr("OK"));
    okButton->setDefault(true);
    buttonBox->addButton(okButton,QDialogButtonBox::AcceptRole);

    QObject::connect(buttonBox,&QDialogButtonBox::rejected,this,&QDialog::reject);
    QObject::connect(buttonBox,&QDialogButtonBox::accepted,this,&QDialog::accept);
}

ScreenShotOptions ScreenShotOptionsDialog::getOptions() const
{
    ScreenShotOptions options;
    options.removeBackground = this->removeBackgroundCheck->isChecked();
    options.removeInfoBoxes = this->removeInfoBoxesCheck->isChecked();
    options.removeValueRanges = this->removeValueRangesCheck->isChecked();
    options.removeLocalAxis = this->removeLocalAxisCheck->isChecked();
    options.removeGlobalAxis = this->removeGlobalAxisCheck->isChecked();
    options.removeModelDimensions = this->removeModelDimensionsCheck->isChecked();
    options.cropToContent = this->cropToContentCheck->isChecked();
    return options;
}
