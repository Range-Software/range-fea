#ifndef APPLICATION_SETTINGS_WIDGET_H
#define APPLICATION_SETTINGS_WIDGET_H

#include <QWidget>
#include <QSpinBox>
#include <QComboBox>
#include <QDoubleSpinBox>

#include <rgl_application_settings_widget.h>
#include <rgl_file_chooser_button.h>

#include "application_settings.h"

class ApplicationSettingsWidget : public RApplicationSettingsWidget
{

    Q_OBJECT

    protected:

        //! Application settings.
        ApplicationSettings *applicationSettings;

        //! Solver path file chooser.
        RFileChooserButton *solverFileChooserButton;
        //! Number of threads spin button.
        QSpinBox *nThreadsSpin;
        //! Number of history records spin button.
        QSpinBox *nHistoryRecordsSpin;
        //! Rendering backend combo box.
        QComboBox *renderBackendCombo;
        //! QRhi graphics API combo box.
        QComboBox *rhiApiCombo;
        //! Sliver element highlight angle spin button.
        QDoubleSpinBox *sliverAngleSpin;
        //! Default model file format combo box.
        QComboBox *modelFormatCombo;
        //! JSON model file layout combo box.
        QComboBox *modelJsonCompactCombo;
        //! Range model file type combo box.
        QComboBox *modelRangeBinaryCombo;

    public:

        //! Constructor.
        explicit ApplicationSettingsWidget(ApplicationSettings *applicationSettings, QWidget *parent = nullptr);

    private:

        //! Create tab containing general settings.
        QWidget *createGeneralTab();

        //! Enable only the option which belongs to the default model file format.
        void updateModelFormatOptions();

        //! Select the item carrying the given value, without emitting a change.
        static void selectComboValue(QComboBox *comboBox, int value);

    public slots:

        //! Set default values.
        void setDefaultValues();

    protected slots:

        //! Range solver path changed.
        void onSolverPathChanged(const QString &solverPath);

        //! Number of threads changed.
        void onNThreadsChanged(int nThreads);

        //! Number of history records changed.
        void onNHistoryRecordsChanged(int nHistoryRecords);

        //! Rendering backend changed.
        void onRenderBackendChanged(int index);

        //! QRhi graphics API changed.
        void onRhiApiChanged(int index);

        //! Sliver element highlight angle changed.
        void onSliverAngleChanged(double sliverAngle);

        //! Default model file format changed.
        void onModelFormatChanged(int index);

        //! JSON model file layout changed.
        void onModelJsonCompactChanged(int index);

        //! Range model file type changed.
        void onModelRangeBinaryChanged(int index);

};

#endif // APPLICATION_SETTINGS_WIDGET_H
