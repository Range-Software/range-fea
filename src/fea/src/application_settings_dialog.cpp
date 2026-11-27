#include <QVBoxLayout>
#include <QDialogButtonBox>

#include <rgl_icon.h>

#include "application_settings_dialog.h"
#include "application_settings_widget.h"

ApplicationSettingsDialog::ApplicationSettingsDialog(ApplicationSettings *applicationSettings, QWidget *parent)
    : QDialog(parent)
{
    QIcon defaultIcon = RIcon::fromFile(":/icons/action/pixmaps/range-undo.svg");
    QIcon closeIcon = RIcon::fromFile(":/icons/action/pixmaps/range-close.svg");

    this->setWindowTitle(tr("Application settings"));

    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout(mainLayout);

    ApplicationSettingsWidget *applicationSettingsWidget = new ApplicationSettingsWidget(applicationSettings);
    mainLayout->addWidget(applicationSettingsWidget);

    QDialogButtonBox *buttonBox = new QDialogButtonBox;
    mainLayout->addWidget(buttonBox);

    QPushButton *defaultButton = new QPushButton(defaultIcon, tr("Default"));
    buttonBox->addButton(defaultButton,QDialogButtonBox::ResetRole);

    QPushButton *closeButton = new QPushButton(closeIcon, tr("Close"));
    buttonBox->addButton(closeButton,QDialogButtonBox::AcceptRole);

    QObject::connect(buttonBox,&QDialogButtonBox::accepted,this,&QDialog::close);

    QObject::connect(defaultButton,&QPushButton::clicked,applicationSettingsWidget,&ApplicationSettingsWidget::setDefaultValues);

    this->resize(this->sizeHint().expandedTo(QSize(760,480)));
}
