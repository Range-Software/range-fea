#ifndef REMESH_SURFACE_DIALOG_H
#define REMESH_SURFACE_DIALOG_H

#include <QDialog>
#include <QDoubleSpinBox>
#include <QLabel>

#include "session_entity_id.h"
#include "value_line_edit.h"

class RemeshSurfaceDialog : public QDialog
{

    Q_OBJECT

    public:

        //! Dialog values.
        struct Values
        {
            double minEdgeLength;
            double maxEdgeLength;
            double maxDeviation;
            double featureAngle;
        };

    protected:

        //! Model ID.
        uint modelID;
        //! Selected entity IDs.
        QList<SessionEntityID> entityIDs;
        //! Diagonal of bounding box of selected surfaces.
        double diagonal;
        //! Minimum edge length.
        ValueLineEdit *minEdgeLengthEdit;
        //! Maximum edge length.
        ValueLineEdit *maxEdgeLengthEdit;
        //! Maximum deviation.
        ValueLineEdit *maxDeviationEdit;
        //! Maximum deviation relative to the size of selected surfaces.
        QLabel *maxDeviationHint;
        //! Feature angle.
        QDoubleSpinBox *featureAngleSpin;

    public:

        //! Constructor.
        explicit RemeshSurfaceDialog(uint modelID, const QList<SessionEntityID> &entityIDs, QWidget *parent = nullptr);

        //! Execute dialog.
        int exec() override;

    protected:

        //! Set values to widgets.
        void setValues(const Values &values);

        //! Get values from widgets.
        Values getValues() const;

    protected slots:

        //! Reset values to defaults.
        void resetToDefaults();

        //! Update hint with relative deviation.
        void updateHint();

};

#endif // REMESH_SURFACE_DIALOG_H
