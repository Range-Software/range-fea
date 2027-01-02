#ifndef FLUID_SETUP_WIDGET_H
#define FLUID_SETUP_WIDGET_H

#include <QWidget>

#include <rml_fluid_setup.h>

class QCheckBox;
class QLabel;
class ValueLineEdit;

class FluidSetupWidget : public QWidget
{
    Q_OBJECT

    protected:

        //! Fluid setup.
        RFluidSetup fluidSetup;
        //! Turbulence intensity input, used by k-epsilon model only.
        QLabel *labelTurbulenceIntensity;
        ValueLineEdit *lineTurbulenceIntensity;
        //! Interface tracking, available for laminar flow only.
        QCheckBox *checkInterfaceTracking;

    public:

        //! Constructor.
        explicit FluidSetupWidget(const RFluidSetup &fluidSetup, QWidget *parent = nullptr);

    signals:

        //! Fluid setup has changed.
        void changed(const RFluidSetup &fluidSetup);

    private:

        //! Enable only inputs used by selected turbulence model.
        void updateInputs();

    private slots:

        void onTurbulenceModelChanged(int index);

        void onTurbulenceIntensityChanged(double turbulenceIntensity);

        void onInterfaceTrackingToggled(bool checked);

};

#endif // FLUID_SETUP_WIDGET_H
