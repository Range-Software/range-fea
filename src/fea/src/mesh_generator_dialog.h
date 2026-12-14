#ifndef MESH_GENERATOR_DIALOG_H
#define MESH_GENERATOR_DIALOG_H

#include <QDialog>
#include <QCheckBox>
#include <QGroupBox>
#include <QComboBox>
#include <QLabel>

#include <rml_mesh_input.h>
#include <rml_model.h>

#include "value_line_edit.h"

class MeshGeneratorDialog : public QDialog
{
    Q_OBJECT

    protected:

        //! Model ID.
        uint modelID;
        //! Order of generated elements combo box.
        QComboBox *elementOrderComboBox;
        //! Keep results check box.
        QCheckBox *surfaceIntegrityCheck;
        //! Quality mesh group box.
        QGroupBox *qualityMeshGroupBox;
        //! Volume constraint.
        ValueLineEdit *volumeConstraintEdit;
        //! Equivalent edge length and estimated number of elements.
        QLabel *meshEstimateLabel;
        //! Lower and upper estimate of the volume to be meshed.
        double domainVolumeMin;
        double domainVolumeMax;
        //! Lower and upper ratio between number of elements and domain volume / maximum element volume.
        double elementFactorMin;
        double elementFactorMax;
        //! Mesh size function group box.
        QGroupBox *meshSizeFunctionGroupBox;
        //! Mesh size source variable.
        QComboBox *meshSizeFunctionSourceComboBox;
        //! Mesh size function minimum value.
        ValueLineEdit *meshSizeFunctionMinValueEdit;
        //! Mesh size function maximum value.
        ValueLineEdit *meshSizeFunctionMaxValueEdit;
        //! Reconstruct check box.
        QCheckBox *reconstructCheck;
        //! Keep results check box.
        QCheckBox *keepResultsCheck;

        RMeshInput meshInput;

    public:

        //! Constructor.
        explicit MeshGeneratorDialog(uint modelID, QWidget *parent = nullptr);

        //! Overloaded exec function.
        int exec();

    private:

        //! Update mesh generator input.
        void updateMeshInput();

        //! Update equivalent edge length and estimated number of elements.
        void updateMeshEstimate();

        //! Find lower and upper estimate of the volume enclosed by surfaces (or of existing volume mesh).
        static void findDomainVolume(const RModel &rModel, double &volumeMin, double &volumeMax);

        //! Find edge length of a regular tetrahedron with given volume.
        static double findEdgeLength(double volume);

    private slots:

        //! Surface integrity checkbox state changed.
        void onSurfaceIntegrityStateChanged(Qt::CheckState);

        //! Quality mesh group box clicked.
        void onQualityMeshGroupBoxClicked(bool);

        //! Volume constraint value changed.
        void onVolumeConstraintValueChanged(double);

        //! Mesh size function minimum value changed.
        void onMeshSizeFunctionMinValueChanged(double);

        //! Mesh size function maximum value changed.
        void onMeshSizeFunctionMaxValueChanged(double);

        //! Reconstruct checkbox state changed.
        void onReconstructStateChanged(Qt::CheckState);

        //! Keep results checkbox state changed.
        void onKeepResultsStateChanged(Qt::CheckState);

        //! Order of generated elements changed.
        void onElementOrderChanged(int);

};

#endif // MESH_GENERATOR_DIALOG_H
