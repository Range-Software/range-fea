#ifndef COARSEN_SURFACE_DIALOG_H
#define COARSEN_SURFACE_DIALOG_H

#include <QDialog>
#include <QLabel>

#include <utility>
#include <vector>

#include "session_entity_id.h"
#include "value_line_edit.h"

class CoarsenSurfaceDialog : public QDialog
{

    Q_OBJECT

    public:

        //! Statistics of selected surfaces used to put dialog values into perspective.
        struct Statistics
        {
            //! Size of bounding box.
            double size[3] = {0.0,0.0,0.0};
            //! Shortest edge and area of each element.
            std::vector<std::pair<double,double>> elements;
            //! Sorted shortest edges of elements.
            std::vector<double> shortestEdges;
            //! Sorted areas of elements.
            std::vector<double> areas;
        };

    protected:

        //! Model ID.
        uint modelID;
        //! Selected entity IDs.
        const QList<SessionEntityID> &entityIDs;
        //! Edge length.
        ValueLineEdit *edgeLengthEdit;
        //! Element area.
        ValueLineEdit *elementAreaEdit;
        //! Hints with effect of values on selected surfaces.
        QLabel *edgeLengthHint;
        QLabel *elementAreaHint;
        QLabel *removedHint;
        //! Statistics of selected surfaces.
        Statistics statistics;

    public:

        //! Constructor.
        explicit CoarsenSurfaceDialog(uint modelID, const QList<SessionEntityID> &entityIDs, QWidget *parent = nullptr);

        //! Execute dialog.
        int exec();

    protected:

        //! Find shortest edge and smallest area.
        void findGeometryLimits();

        //! Find statistics of selected surfaces.
        Statistics findStatistics() const;

        //! Format count of items as "count of total (percent %)".
        static QString formatCount(size_t count, size_t total);

    protected slots:

        //! Update hints with effect of current values on selected surfaces.
        void updateHints();

};

#endif // COARSEN_SURFACE_DIALOG_H
