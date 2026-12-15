#include <QVBoxLayout>
#include <QFormLayout>
#include <QIcon>
#include <QLabel>
#include <QLocale>
#include <QPushButton>
#include <QDialogButtonBox>

#include <rbl_job_manager.h>
#include <rbl_utils.h>

#include "fix_sliver_elements_dialog.h"
#include "application.h"
#include "application_settings.h"
#include "model_action.h"
#include "session.h"
#include "model.h"
#include <rgl_icon.h>

FixSliverElementsDialog::FixSliverElementsDialog(uint modelID, QWidget *parent)
    : QDialog(parent)
    , modelID(modelID)
{
    QIcon cancelIcon = RIcon::fromFile(":/icons/action/pixmaps/range-cancel.svg");
    QIcon okIcon = RIcon::fromFile(":/icons/action/pixmaps/range-ok.svg");

    const Model &rModel = Application::instance()->getSession()->getModel(this->modelID);
    this->minAngles = rModel.findElementMinAngles();

    this->setWindowTitle(tr("Fix sliver elements"));

    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout (mainLayout);

    QLabel *label = new QLabel(tr("Fix sliver elements for model") + " <b>" + rModel.getName() + "</b>");
    mainLayout->addWidget(label);

    QFormLayout *toleranceLayout = new QFormLayout;
    mainLayout->addLayout(toleranceLayout);

    this->sliverAngleSpin = new QDoubleSpinBox;
    this->sliverAngleSpin->setRange(0.0,60.0);
    this->sliverAngleSpin->setDecimals(2);
    this->sliverAngleSpin->setSingleStep(1.0);
    this->sliverAngleSpin->setSuffix(QString(" %1").arg(QChar(0x00B0)));
    // Same angle as used to highlight sliver elements in the model.
    this->sliverAngleSpin->setValue(Application::instance()->getApplicationSettings()->getSliverAngle());
    this->sliverAngleSpin->setToolTip(tr("Elements with smallest angle below this value are considered slivers. "
                                         "A sliver is fixed by flipping or collapsing its edges, if the shape is preserved."));
    toleranceLayout->addRow(tr("Sliver angle") + ":",this->sliverAngleSpin);

    this->sliverCountHint = new QLabel;
    this->sliverCountHint->setWordWrap(true);
    this->sliverCountHint->setForegroundRole(QPalette::PlaceholderText);
    toleranceLayout->addRow(QString(),this->sliverCountHint);

    QDialogButtonBox *buttonBox = new QDialogButtonBox;
    mainLayout->addWidget(buttonBox);

    QPushButton *cancelButton = new QPushButton(cancelIcon, tr("Cancel"));
    buttonBox->addButton(cancelButton,QDialogButtonBox::RejectRole);

    QPushButton *okButton = new QPushButton(okIcon, tr("OK"));
    buttonBox->addButton(okButton,QDialogButtonBox::AcceptRole);

    QObject::connect(this->sliverAngleSpin,&QDoubleSpinBox::valueChanged,this,&FixSliverElementsDialog::updateHint);
    QObject::connect(buttonBox,&QDialogButtonBox::rejected,this,&QDialog::reject);
    QObject::connect(buttonBox,&QDialogButtonBox::accepted,this,&QDialog::accept);

    this->updateHint();
}

int FixSliverElementsDialog::exec()
{
    int retVal = QDialog::exec();

    if (retVal == QDialog::Accepted)
    {
        ModelActionInput modelActionInput(this->modelID);
        modelActionInput.setFixSliverElements(R_DEG_TO_RAD(this->sliverAngleSpin->value()));

        ModelAction *modelAction = new ModelAction;
        modelAction->setAutoDelete(true);
        modelAction->addAction(modelActionInput);
        RJobManager::getInstance().submit(modelAction);
    }

    return retVal;
}

void FixSliverElementsDialog::updateHint()
{
    QLocale locale;
    uint nSlivers = Model::countSliverElements(this->minAngles,R_DEG_TO_RAD(this->sliverAngleSpin->value()));

    QString text = tr("Elements to be fixed: %1 of %2").arg(locale.toString(nSlivers),locale.toString(qulonglong(this->minAngles.size())));
    if (nSlivers > 0)
    {
        text += "\n" + tr("Slivers which can not be fixed without changing the shape are kept. Use Remesh surface to remove them.");
    }
    if (!this->minAngles.empty())
    {
        text += "\n" + tr("Smallest element angle") + ": " + locale.toString(R_RAD_TO_DEG(this->minAngles.front()),'f',2) + " °"
              + " (" + tr("median") + " " + locale.toString(R_RAD_TO_DEG(this->minAngles[this->minAngles.size()/2]),'f',1) + " °)";
    }
    this->sliverCountHint->setText(text);
}
