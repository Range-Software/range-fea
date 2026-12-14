#ifndef FIND_SLIVER_ELEMENTS_DIALOG_H
#define FIND_SLIVER_ELEMENTS_DIALOG_H

#include <vector>

#include <QDialog>
#include <QDoubleSpinBox>
#include <QLabel>

class FindSliverElementsDialog : public QDialog
{

        Q_OBJECT

        protected:

            //! Model ID.
            uint modelID;
            //! Sorted smallest angles of model elements (in radians).
            std::vector<double> minAngles;
            //! Sliver angle (smallest element angle) in degrees.
            QDoubleSpinBox *sliverAngleSpin;
            //! Number of sliver elements for current sliver angle.
            QLabel *sliverCountHint;

        public:

            //! Constructor.
            explicit FindSliverElementsDialog(uint modelID,QWidget *parent = nullptr);

            //! Overloaded exec function.
            int exec();

        protected slots:

            //! Update number of sliver elements.
            void updateHint();

};

#endif // FIND_SLIVER_ELEMENTS_DIALOG_H
