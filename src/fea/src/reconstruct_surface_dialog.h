#ifndef RECONSTRUCT_SURFACE_DIALOG_H
#define RECONSTRUCT_SURFACE_DIALOG_H

#include <QDialog>
#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QLabel>

#include <vector>

#include "session_entity_id.h"
#include "value_line_edit.h"

class ReconstructSurfaceDialog : public QDialog
{

    Q_OBJECT

    public:

        //! Dialog values.
        struct Values
        {
            double angleTolerance;
            double distanceTolerance;
            double minEdgeLength;
            double sliverAngle;
            bool delaunay;
            bool refine;
            double qualityAngle;
            double maxEdgeLength;
        };

        //! Statistics of selected surfaces used to put dialog values into perspective.
        struct Statistics
        {
            //! Number of elements.
            uint nElements = 0;
            //! Size of bounding box.
            double size[3] = {0.0,0.0,0.0};
            //! Diagonal of bounding box.
            double diagonal = 0.0;
            //! Sorted lengths of unique edges.
            std::vector<double> edgeLengths;
            //! Sorted smallest angles of elements [deg].
            std::vector<double> elementAngles;
            //! Sorted angles between normals of neighboring elements [deg].
            std::vector<double> neighborAngles;
        };

    protected:

        //! Model ID.
        uint modelID;
        //! Selected entity IDs.
        const QList<SessionEntityID> &entityIDs;
        //! Angle tolerance.
        QDoubleSpinBox *angleToleranceSpin;
        //! Distance tolerance.
        ValueLineEdit *distanceToleranceEdit;
        //! Minimum edge length.
        ValueLineEdit *minEdgeLengthEdit;
        //! Sliver angle.
        QDoubleSpinBox *sliverAngleSpin;
        //! Delaunay triangulation.
        QCheckBox *delaunayCheck;
        //! Quality mesh (node insertion).
        QCheckBox *refineCheck;
        //! Quality (minimum) angle.
        QDoubleSpinBox *qualityAngleSpin;
        //! Maximum edge length.
        ValueLineEdit *maxEdgeLengthEdit;
        //! Hints with effect of values on selected surfaces.
        QLabel *angleToleranceHint;
        QLabel *distanceToleranceHint;
        QLabel *minEdgeLengthHint;
        QLabel *sliverAngleHint;
        QLabel *qualityAngleHint;
        QLabel *maxEdgeLengthHint;
        //! Statistics of selected surfaces.
        Statistics statistics;

    public:

        //! Constructor.
        explicit ReconstructSurfaceDialog(uint modelID, const QList<SessionEntityID> &entityIDs, QWidget *parent = nullptr);

        //! Execute dialog.
        int exec();

    protected:

        //! Find default values for selected surfaces.
        Values findDefaultValues() const;

        //! Find statistics of selected surfaces.
        Statistics findStatistics() const;

        //! Format count of items as "count of total (percent %)".
        static QString formatCount(size_t count, size_t total);

        //! Format length with units.
        static QString formatLength(double length);

        //! Set values to widgets.
        void setValues(const Values &values);

        //! Get values from widgets.
        Values getValues() const;

    protected slots:

        //! Reset values to defaults.
        void resetToDefaults();

        //! Quality mesh check box toggled.
        void onRefineToggled(bool checked);

        //! Update hints with effect of current values on selected surfaces.
        void updateHints();

};

#endif // RECONSTRUCT_SURFACE_DIALOG_H
