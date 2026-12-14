#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QDialogButtonBox>

#include <algorithm>
#include <cmath>
#include <vector>

#include <rbl_job_manager.h>
#include <rml_tetrahedron.h>

#include "mesh_generator_dialog.h"
#include "mesh_generator.h"
#include "application.h"
#include "model.h"
#include "session.h"
#include <rgl_icon.h>
#include <rml_variable.h>

MeshGeneratorDialog::MeshGeneratorDialog(uint modelID, QWidget *parent) :
    QDialog(parent),
    modelID(modelID)
{
    const Model &rModel = Application::instance()->getSession()->getModel(this->modelID);

    this->meshInput = rModel.getMeshInput();
    if (rModel.getNVolumes() > 0)
    {
        // A mesh which is there already is generated again with elements of the same order by default.
        this->meshInput.setElementOrder(rModel.findElementOrder());
    }

    this->setWindowTitle(tr("Generate 3D mesh"));

    QIcon cancelIcon = RIcon::fromFile(":/icons/action/pixmaps/range-cancel.svg");
    QIcon okIcon = RIcon::fromFile(":/icons/action/pixmaps/range-ok.svg");

    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout (mainLayout);

    QHBoxLayout *elementOrderLayout = new QHBoxLayout;
    mainLayout->addLayout(elementOrderLayout);

    QLabel *elementOrderLabel = new QLabel(tr("Element order") + ":");
    elementOrderLayout->addWidget(elementOrderLabel);

    this->elementOrderComboBox = new QComboBox;
    elementOrderLayout->addWidget(this->elementOrderComboBox,1);
    this->elementOrderComboBox->addItem(tr("Linear (first order)"),QVariant(1));
    this->elementOrderComboBox->addItem(tr("Quadratic (second order)"),QVariant(2));
    this->elementOrderComboBox->setToolTip(tr("Quadratic elements have an additional node in the middle of each edge."));
    this->elementOrderComboBox->setCurrentIndex(this->elementOrderComboBox->findData(QVariant(int(this->meshInput.getElementOrder()))));

    this->surfaceIntegrityCheck = new QCheckBox(tr("Check surface integrity"));
    mainLayout->addWidget(this->surfaceIntegrityCheck);
    this->surfaceIntegrityCheck->setChecked(rModel.getNVolumes() == 0);

    this->reconstructCheck = new QCheckBox(tr("Reconstruct mesh (reuse current nodes)"));
    mainLayout->addWidget(this->reconstructCheck);
    this->reconstructCheck->setChecked(this->meshInput.getReconstruct());
    this->reconstructCheck->setEnabled(rModel.getNVolumes() > 0);

    this->keepResultsCheck = new QCheckBox(tr("Keep computed results"));
    mainLayout->addWidget(this->keepResultsCheck);
    this->keepResultsCheck->setChecked(this->meshInput.getKeepResults());
    this->keepResultsCheck->setEnabled(rModel.getNVariables() > 0);

    this->qualityMeshGroupBox = new QGroupBox(tr("Quality mesh"));
    mainLayout->addWidget(this->qualityMeshGroupBox);
    this->qualityMeshGroupBox->setCheckable(true);
    this->qualityMeshGroupBox->setChecked(this->meshInput.getQualityMesh());

    QGridLayout *qualityMeshLayout = new QGridLayout;
    this->qualityMeshGroupBox->setLayout(qualityMeshLayout);

    QLabel *label = new QLabel(tr("Maximum element volume") + ":");
    qualityMeshLayout->addWidget(label,0,0,1,1);

    this->volumeConstraintEdit = new ValueLineEdit(0.0,1e99);
    qualityMeshLayout->addWidget(this->volumeConstraintEdit,0,1,1,1);
    this->volumeConstraintEdit->setValue(this->meshInput.getVolumeConstraint());

    QLabel *volumeConstraintUnitsLabel = new QLabel("[m^3]");
    qualityMeshLayout->addWidget(volumeConstraintUnitsLabel,0,2,1,1);

    this->meshEstimateLabel = new QLabel;
    this->meshEstimateLabel->setWordWrap(true);
    this->meshEstimateLabel->setToolTip(tr("Edge length of a regular tetrahedron with maximum element volume and rough estimate of number of generated elements.") + "\n"
                                        + tr("Thin parts, small features and fine surface triangulation increase number of elements."));
    qualityMeshLayout->addWidget(this->meshEstimateLabel,1,0,1,3);

    // Ratio between number of generated elements and domain volume / maximum element volume measured on simple solids.
    this->elementFactorMin = 1.5;
    this->elementFactorMax = 2.2;
    MeshGeneratorDialog::findDomainVolume(rModel,this->domainVolumeMin,this->domainVolumeMax);

    if (rModel.getNVolumes() > 0 && this->domainVolumeMax > 0.0)
    {
        // Calibrate ratio on existing mesh if it was generated with volume constraint only.
        const RMeshInput &rPreviousMeshInput = rModel.getMeshInput();
        if (rPreviousMeshInput.getQualityMesh() && !rPreviousMeshInput.getUseSizeFunction() && rPreviousMeshInput.getVolumeConstraint() > 0.0)
        {
            uint nElements = rModel.getNElements(R_ELEMENT_TETRA1) + rModel.getNElements(R_ELEMENT_TETRA2);
            double factor = double(nElements) * rPreviousMeshInput.getVolumeConstraint() / this->domainVolumeMax;
            if (factor >= 1.0 && factor <= 20.0)
            {
                this->elementFactorMin = 0.9 * factor;
                this->elementFactorMax = 1.1 * factor;
            }
        }
    }

    this->meshSizeFunctionGroupBox = new QGroupBox(tr("Generate mesh size function"));
    qualityMeshLayout->addWidget(this->meshSizeFunctionGroupBox,2,0,1,3);
    this->meshSizeFunctionGroupBox->setCheckable(true);
    this->meshSizeFunctionGroupBox->setChecked(false);
    this->meshSizeFunctionGroupBox->setEnabled(rModel.getNVariables() > 0);

    QGridLayout *meshSizeFunctionLayout = new QGridLayout;
    this->meshSizeFunctionGroupBox->setLayout(meshSizeFunctionLayout);

    QLabel *meshSizeFunctionLabel = new QLabel(tr("Source variable") + ":");
    meshSizeFunctionLayout->addWidget(meshSizeFunctionLabel,0,0,1,1);

    this->meshSizeFunctionSourceComboBox = new QComboBox;
    meshSizeFunctionLayout->addWidget(this->meshSizeFunctionSourceComboBox,0,1,1,2);

    for (uint i=0;i<rModel.getNVariables();i++)
    {
        this->meshSizeFunctionSourceComboBox->addItem(rModel.getVariable(i).getName(),
                                                      QVariant(int(rModel.getVariable(i).getType())));
    }

    double initEdgeLenght = MeshGeneratorDialog::findEdgeLength(this->meshInput.getVolumeConstraint());

    QLabel *meshSizeFunctionMinValueLabel = new QLabel(tr("Minimum edge length") + ":");
    meshSizeFunctionLayout->addWidget(meshSizeFunctionMinValueLabel,1,0,1,1);

    this->meshSizeFunctionMinValueEdit = new ValueLineEdit(0.0,1e10);
    this->meshSizeFunctionMinValueEdit->setValue(initEdgeLenght*0.1);
    meshSizeFunctionLayout->addWidget(this->meshSizeFunctionMinValueEdit,1,1,1,1);

    QLabel *meshSizeFunctionMinValueUnitsLabel = new QLabel("[m]");
    meshSizeFunctionLayout->addWidget(meshSizeFunctionMinValueUnitsLabel,1,2,1,1);

    QLabel *meshSizeFunctionMaxValueLabel = new QLabel(tr("Maximum edge length") + ":");
    meshSizeFunctionLayout->addWidget(meshSizeFunctionMaxValueLabel,2,0,1,1);

    this->meshSizeFunctionMaxValueEdit = new ValueLineEdit(0.0,1e10);
    this->meshSizeFunctionMaxValueEdit->setValue(initEdgeLenght);
    meshSizeFunctionLayout->addWidget(this->meshSizeFunctionMaxValueEdit,2,1,1,1);

    QLabel *meshSizeFunctionMaxValueUnitsLabel = new QLabel("[m]");
    meshSizeFunctionLayout->addWidget(meshSizeFunctionMaxValueUnitsLabel,2,2,1,1);

    QDialogButtonBox *buttonBox = new QDialogButtonBox;
    mainLayout->addWidget(buttonBox);

    QPushButton *cancelButton = new QPushButton(cancelIcon, tr("Cancel"));
    buttonBox->addButton(cancelButton,QDialogButtonBox::RejectRole);

    QPushButton *okButton = new QPushButton(okIcon, tr("OK"));
    buttonBox->addButton(okButton,QDialogButtonBox::AcceptRole);

    QObject::connect(buttonBox,&QDialogButtonBox::rejected,this,&QDialog::reject);
    QObject::connect(buttonBox,&QDialogButtonBox::accepted,this,&QDialog::accept);

    QObject::connect(this->elementOrderComboBox,&QComboBox::currentIndexChanged,this,&MeshGeneratorDialog::onElementOrderChanged);
    QObject::connect(this->surfaceIntegrityCheck,&QCheckBox::checkStateChanged,this,&MeshGeneratorDialog::onSurfaceIntegrityStateChanged);
    QObject::connect(this->qualityMeshGroupBox,&QGroupBox::clicked,this,&MeshGeneratorDialog::onQualityMeshGroupBoxClicked);
    QObject::connect(this->volumeConstraintEdit,&ValueLineEdit::valueChanged,this,&MeshGeneratorDialog::onVolumeConstraintValueChanged);
    QObject::connect(this->meshSizeFunctionMinValueEdit,&ValueLineEdit::valueChanged,this,&MeshGeneratorDialog::onVolumeConstraintValueChanged);
    QObject::connect(this->meshSizeFunctionMaxValueEdit,&ValueLineEdit::valueChanged,this,&MeshGeneratorDialog::onVolumeConstraintValueChanged);
    QObject::connect(this->reconstructCheck,&QCheckBox::checkStateChanged,this,&MeshGeneratorDialog::onReconstructStateChanged);
    QObject::connect(this->keepResultsCheck,&QCheckBox::checkStateChanged,this,&MeshGeneratorDialog::onKeepResultsStateChanged);
    QObject::connect(this->meshSizeFunctionGroupBox,&QGroupBox::toggled,this,&MeshGeneratorDialog::updateMeshEstimate);

    this->updateMeshEstimate();
}

int MeshGeneratorDialog::exec()
{
    int retVal = QDialog::exec();

    if (retVal == QDialog::Accepted)
    {
        this->updateMeshInput();

        if (this->meshInput.getUseSizeFunction())
        {
            RVariableType meshSizeFunctionVariableType = RVariableType(this->meshSizeFunctionSourceComboBox->currentData().toInt());
            double meshSizeFunctionMinValue = this->meshSizeFunctionMinValueEdit->getValue();
            double meshSizeFunctionMaxValue = this->meshSizeFunctionMaxValueEdit->getValue();

            Model &rModel = Application::instance()->getSession()->getModel(this->modelID);

            QSet<RVariableType> variableList;
            variableList.insert(meshSizeFunctionVariableType);
            RRVector meshSizeFunction = rModel.generateMeshSizeFunction(variableList,
                                                                        meshSizeFunctionMinValue,
                                                                        meshSizeFunctionMaxValue,
                                                                        0.5);
            this->meshInput.setSizeFunctionValues(meshSizeFunction);
        }

        Application::instance()->getSession()->getModel(this->modelID).setMeshInput(this->meshInput);

        MeshGenerator *meshGenerator = new MeshGenerator(this->modelID);
        RJobManager::getInstance().submit(meshGenerator);
    }
    return retVal;
}

void MeshGeneratorDialog::updateMeshInput()
{
    this->meshInput.setElementOrder(uint(this->elementOrderComboBox->currentData().toInt()));
    this->meshInput.setSurfaceIntegrityCheck(this->surfaceIntegrityCheck->isChecked());
    this->meshInput.setQualityMesh(this->qualityMeshGroupBox->isChecked());
    this->meshInput.setUseSizeFunction(this->qualityMeshGroupBox->isChecked() && this->meshSizeFunctionGroupBox->isChecked());
    this->meshInput.setVolumeConstraint(this->volumeConstraintEdit->getValue());
    this->meshInput.setReconstruct(this->reconstructCheck->isChecked());
    this->meshInput.setKeepResults(this->keepResultsCheck->isChecked());

    if (this->meshSizeFunctionMaxValueEdit->getValue() > this->meshSizeFunctionMaxValueEdit->getMaximum())
    {
        this->meshSizeFunctionMaxValueEdit->setValue(this->meshSizeFunctionMaxValueEdit->getMaximum());
    }

    this->meshSizeFunctionMinValueEdit->setRange(this->meshSizeFunctionMaxValueEdit->getMinimum(),
                                                 this->meshSizeFunctionMaxValueEdit->getValue());
    if (this->meshSizeFunctionMinValueEdit->getValue() > this->meshSizeFunctionMaxValueEdit->getValue())
    {
        this->meshSizeFunctionMinValueEdit->setValue(this->meshSizeFunctionMinValueEdit->getMaximum());
    }

    this->updateMeshEstimate();
}

void MeshGeneratorDialog::updateMeshEstimate()
{
    double volumeConstraint = this->volumeConstraintEdit->getValue();

    if (volumeConstraint <= 0.0)
    {
        this->meshEstimateLabel->setText(tr("Element volume is not limited."));
        return;
    }

    QLocale locale;

    QString text = tr("Edge length") + " ≈ " + locale.toString(MeshGeneratorDialog::findEdgeLength(volumeConstraint),'g',3) + " [m]";

    if (this->meshSizeFunctionGroupBox->isChecked())
    {
        text += "\n" + tr("Number of elements is controlled by mesh size function.");
    }
    else if (this->domainVolumeMax > 0.0)
    {
        // Round to two significant digits.
        auto roundCount = [](double value) -> qlonglong
        {
            if (value < 100.0)
            {
                return qlonglong(std::ceil(value));
            }
            double scale = std::pow(10.0,std::floor(std::log10(value)) - 1.0);
            return qlonglong(std::round(value / scale) * scale);
        };

        qlonglong nMin = roundCount(this->elementFactorMin * this->domainVolumeMin / volumeConstraint);
        qlonglong nMax = roundCount(this->elementFactorMax * this->domainVolumeMax / volumeConstraint);

        text += "\n" + tr("Estimated number of elements") + ": ";
        if (nMin >= nMax)
        {
            text += "≈ " + locale.toString(nMax);
        }
        else
        {
            text += locale.toString(nMin) + " – " + locale.toString(nMax);
        }
    }

    this->meshEstimateLabel->setText(text);
}

void MeshGeneratorDialog::findDomainVolume(const RModel &rModel, double &volumeMin, double &volumeMax)
{
    volumeMin = volumeMax = 0.0;

    // Existing volume mesh gives exact volume.
    if (rModel.getNVolumes() > 0)
    {
        double volume = 0.0;
        for (uint i=0;i<rModel.getNVolumes();i++)
        {
            const RVolume &rVolume = rModel.getVolume(i);
            for (uint j=0;j<rVolume.size();j++)
            {
                const RElement &rElement = rModel.getElement(rVolume.get(j));
                if (rElement.getType() == R_ELEMENT_TETRA1 || rElement.getType() == R_ELEMENT_TETRA2)
                {
                    volume += std::fabs(RTetrahedron::findVolume(rModel.getNode(rElement.getNodeId(0)),
                                                                 rModel.getNode(rElement.getNodeId(1)),
                                                                 rModel.getNode(rElement.getNodeId(2)),
                                                                 rModel.getNode(rElement.getNodeId(3))));
                }
            }
        }
        if (volume > 0.0)
        {
            volumeMin = volumeMax = volume;
            return;
        }
    }

    // Otherwise cast parallel rays along Z axis through surface triangles (orientation of normals is not needed).
    struct Triangle
    {
        double x[3], y[3], z[3];
    };
    std::vector<Triangle> triangles;

    double xmin = 0.0, xmax = 0.0, ymin = 0.0, ymax = 0.0;
    bool first = true;

    auto addTriangle = [&](const RElement &rElement, uint n1, uint n2, uint n3)
    {
        Triangle triangle;
        const uint ids[3] = {n1,n2,n3};
        for (uint k=0;k<3;k++)
        {
            const RNode &rNode = rModel.getNode(rElement.getNodeId(ids[k]));
            triangle.x[k] = rNode.getX();
            triangle.y[k] = rNode.getY();
            triangle.z[k] = rNode.getZ();
            if (first)
            {
                xmin = xmax = triangle.x[k];
                ymin = ymax = triangle.y[k];
                first = false;
            }
            xmin = std::min(xmin,triangle.x[k]);
            xmax = std::max(xmax,triangle.x[k]);
            ymin = std::min(ymin,triangle.y[k]);
            ymax = std::max(ymax,triangle.y[k]);
        }
        triangles.push_back(triangle);
    };

    for (uint i=0;i<rModel.getNSurfaces();i++)
    {
        const RSurface &rSurface = rModel.getSurface(i);
        for (uint j=0;j<rSurface.size();j++)
        {
            const RElement &rElement = rModel.getElement(rSurface.get(j));
            switch (rElement.getType())
            {
                case R_ELEMENT_TRI1:
                case R_ELEMENT_TRI2:
                    addTriangle(rElement,0,1,2);
                    break;
                case R_ELEMENT_QUAD1:
                    addTriangle(rElement,0,1,2);
                    addTriangle(rElement,0,2,3);
                    break;
                default:
                    break;
            }
        }
    }

    if (triangles.empty() || xmax <= xmin || ymax <= ymin)
    {
        return;
    }

    const int nRays = 128;
    const double dx = (xmax - xmin) / nRays;
    const double dy = (ymax - ymin) / nRays;
    // Offset rays from regular positions to avoid hitting edges of axis aligned geometry.
    const double offsetX = 0.5 + 0.0137;
    const double offsetY = 0.5 - 0.0213;

    std::vector<std::vector<double>> hits(nRays*nRays);

    for (const Triangle &t : triangles)
    {
        double area = (t.x[1] - t.x[0]) * (t.y[2] - t.y[0]) - (t.x[2] - t.x[0]) * (t.y[1] - t.y[0]);
        if (area == 0.0)
        {
            continue;
        }

        double txmin = std::min({t.x[0],t.x[1],t.x[2]});
        double txmax = std::max({t.x[0],t.x[1],t.x[2]});
        double tymin = std::min({t.y[0],t.y[1],t.y[2]});
        double tymax = std::max({t.y[0],t.y[1],t.y[2]});

        int imin = std::max(0,int(std::ceil((txmin - xmin) / dx - offsetX)));
        int imax = std::min(nRays-1,int(std::floor((txmax - xmin) / dx - offsetX)));
        int jmin = std::max(0,int(std::ceil((tymin - ymin) / dy - offsetY)));
        int jmax = std::min(nRays-1,int(std::floor((tymax - ymin) / dy - offsetY)));

        for (int i=imin;i<=imax;i++)
        {
            double px = xmin + (i + offsetX) * dx;
            for (int j=jmin;j<=jmax;j++)
            {
                double py = ymin + (j + offsetY) * dy;

                // Barycentric coordinates of ray in XY projection of triangle.
                double l1 = ((t.x[1] - px) * (t.y[2] - py) - (t.x[2] - px) * (t.y[1] - py)) / area;
                double l2 = ((t.x[2] - px) * (t.y[0] - py) - (t.x[0] - px) * (t.y[2] - py)) / area;
                double l3 = 1.0 - l1 - l2;
                if (l1 < 0.0 || l2 < 0.0 || l3 < 0.0)
                {
                    continue;
                }
                hits[i*nRays+j].push_back(l1 * t.z[0] + l2 * t.z[1] + l3 * t.z[2]);
            }
        }
    }

    double lengthParity = 0.0;
    double lengthSpan = 0.0;

    for (std::vector<double> &rayHits : hits)
    {
        if (rayHits.size() < 2)
        {
            continue;
        }
        std::sort(rayHits.begin(),rayHits.end());

        // Merge duplicate hits (ray passing through shared edge or vertex).
        double tolerance = 1.0e-9 * (std::fabs(rayHits.front()) + std::fabs(rayHits.back()) + (rayHits.back() - rayHits.front()));
        std::vector<double> uniqueHits;
        for (double z : rayHits)
        {
            if (uniqueHits.empty() || z - uniqueHits.back() > tolerance)
            {
                uniqueHits.push_back(z);
            }
        }

        // Parity counts internal surfaces (interfaces between bodies) as boundaries, span fills cavities.
        for (size_t k=0;k+1<uniqueHits.size();k+=2)
        {
            lengthParity += uniqueHits[k+1] - uniqueHits[k];
        }
        lengthSpan += uniqueHits.back() - uniqueHits.front();
    }

    volumeMin = lengthParity * dx * dy;
    volumeMax = lengthSpan * dx * dy;
}

double MeshGeneratorDialog::findEdgeLength(double volume)
{
    return std::cbrt(12.0 * volume / std::sqrt(2.0));
}

void MeshGeneratorDialog::onSurfaceIntegrityStateChanged(Qt::CheckState)
{
    this->updateMeshInput();
}

void MeshGeneratorDialog::onQualityMeshGroupBoxClicked(bool)
{
    this->updateMeshInput();
}

void MeshGeneratorDialog::onVolumeConstraintValueChanged(double)
{
    this->updateMeshInput();
}

void MeshGeneratorDialog::onMeshSizeFunctionMinValueChanged(double)
{
    this->updateMeshInput();
}

void MeshGeneratorDialog::onMeshSizeFunctionMaxValueChanged(double)
{
    this->updateMeshInput();
}

void MeshGeneratorDialog::onReconstructStateChanged(Qt::CheckState)
{
    this->updateMeshInput();
}

void MeshGeneratorDialog::onKeepResultsStateChanged(Qt::CheckState)
{
    this->updateMeshInput();
}

void MeshGeneratorDialog::onElementOrderChanged(int)
{
    this->updateMeshInput();
}
