#include <QCheckBox>
#include <QComboBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QVBoxLayout>

#include "fluid_setup_widget.h"
#include "value_line_edit.h"

FluidSetupWidget::FluidSetupWidget(const RFluidSetup &fluidSetup, QWidget *parent)
    : QWidget(parent)
    , fluidSetup(fluidSetup)
{
    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout(mainLayout);

    QGroupBox *groupBox = new QGroupBox(tr("Fluid flow setup"));
    mainLayout->addWidget(groupBox);

    QGridLayout *groupLayout = new QGridLayout;
    groupBox->setLayout(groupLayout);

    // Turbulence model
    QLabel *labelTurbulenceModel = new QLabel(tr("Turbulence model"));
    groupLayout->addWidget(labelTurbulenceModel,0,0);

    QComboBox *comboTurbulenceModel = new QComboBox();
    for (uint i=0;i<R_TURBULENCE_MODEL_N_TYPES;i++)
    {
        comboTurbulenceModel->addItem(RFluidSetup::getTurbulenceModelName(RTurbulenceModel(i)));
    }
    comboTurbulenceModel->setCurrentIndex(this->fluidSetup.getTurbulenceModel());
    comboTurbulenceModel->setToolTip(tr("Zero-equation model finds turbulent viscosity from local velocity and distance to the nearest wall. "
                                        "It is made for air flow in rooms and overestimates friction in channels and pipes. "
                                        "At least one wall is needed.")
                                     + "\n\n"
                                     + tr("k-epsilon model solves two more equations for turbulence carried by the flow. "
                                          "It is slower but more accurate, mainly in recirculating flow."));
    groupLayout->addWidget(comboTurbulenceModel,0,1);

    QObject::connect(comboTurbulenceModel,&QComboBox::currentIndexChanged,this,&FluidSetupWidget::onTurbulenceModelChanged);

    // Turbulence intensity, a fraction shown in percent
    this->labelTurbulenceIntensity = new QLabel(tr("Turbulence intensity at inflow") + " [%]");
    groupLayout->addWidget(this->labelTurbulenceIntensity,1,0);

    this->lineTurbulenceIntensity = new ValueLineEdit(0.0,100.0);
    this->lineTurbulenceIntensity->setValue(100.0 * this->fluidSetup.getTurbulenceIntensity());
    this->lineTurbulenceIntensity->setToolTip(tr("Velocity fluctuation relative to the velocity at inflow surfaces. "
                                                 "Usual values are from 1 to 10 %. "
                                                 "It is used by k-epsilon model."));
    groupLayout->addWidget(this->lineTurbulenceIntensity,1,1);

    QObject::connect(this->lineTurbulenceIntensity,&ValueLineEdit::valueChanged,this,&FluidSetupWidget::onTurbulenceIntensityChanged);

    // Interface tracking
    this->checkInterfaceTracking = new QCheckBox(tr("Track interface of two fluids"));
    this->checkInterfaceTracking->setChecked(this->fluidSetup.getInterfaceTracking());
    this->checkInterfaceTracking->setToolTip(tr("Computes flow of two fluids which do not mix, such as water and air. "
                                                "Materials of volumes say where each of the fluids is at the beginning. "
                                                "The flow has to be laminar and the time solver enabled.")
                                             + "\n\n"
                                             + tr("Surface tension is not included."));
    groupLayout->addWidget(this->checkInterfaceTracking,2,0,1,2);

    QObject::connect(this->checkInterfaceTracking,&QCheckBox::toggled,this,&FluidSetupWidget::onInterfaceTrackingToggled);

    this->updateInputs();
}

void FluidSetupWidget::updateInputs()
{
    const bool enabled = (this->fluidSetup.getTurbulenceModel() == R_TURBULENCE_MODEL_K_EPSILON);
    this->labelTurbulenceIntensity->setEnabled(enabled);
    this->lineTurbulenceIntensity->setEnabled(enabled);

    // A setting which can not be computed has to stay available to be switched off.
    this->checkInterfaceTracking->setEnabled(this->fluidSetup.getTurbulenceModel() == R_TURBULENCE_MODEL_NONE ||
                                             this->fluidSetup.getInterfaceTracking());
}

void FluidSetupWidget::onTurbulenceModelChanged(int index)
{
    this->fluidSetup.setTurbulenceModel(RTurbulenceModel(index));
    this->updateInputs();
    emit this->changed(this->fluidSetup);
}

void FluidSetupWidget::onTurbulenceIntensityChanged(double turbulenceIntensity)
{
    this->fluidSetup.setTurbulenceIntensity(0.01 * turbulenceIntensity);
    emit this->changed(this->fluidSetup);
}

void FluidSetupWidget::onInterfaceTrackingToggled(bool checked)
{
    this->fluidSetup.setInterfaceTracking(checked);
    this->updateInputs();
    emit this->changed(this->fluidSetup);
}
