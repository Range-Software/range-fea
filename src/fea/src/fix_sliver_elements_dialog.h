#ifndef FIXSLIVERELEMENTSDIALOG_H
#define FIXSLIVERELEMENTSDIALOG_H

#include <vector>

#include <QDialog>
#include <QDoubleSpinBox>
#include <QLabel>

class FixSliverElementsDialog : public QDialog
{

        Q_OBJECT

        protected:

            //! Model ID.
            uint modelID;
            //! Sorted smallest angles of model elements (in radians).
            std::vector<double> minAngles;
            //! Sliver angle (smallest element angle) in degrees.
            QDoubleSpinBox *sliverAngleSpin;
            //! Number of sliver elements to be fixed for current sliver angle.
            QLabel *sliverCountHint;

        public:

            //! Constructor.
            explicit FixSliverElementsDialog(uint modelID,QWidget *parent = nullptr);

            //! Overloaded exec function.
            int exec();

        protected slots:

            //! Update number of sliver elements to be fixed.
            void updateHint();

};

#endif // FIXSLIVERELEMENTSDIALOG_H
