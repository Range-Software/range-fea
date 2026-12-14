#include <QVBoxLayout>
#include <QFormLayout>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QGroupBox>
#include <QLocale>

#include <algorithm>
#include <array>
#include <cmath>
#include <tuple>
#include <float.h>

#include <rbl_utils.h>
#include <rbl_job_manager.h>
#include <rml_surface_reconstructor.h>

#include "reconstruct_surface_dialog.h"
#include "model_action.h"
#include "application.h"
#include "model.h"
#include "session.h"
#include <rgl_icon.h>

// Last used values (per model).
static uint lastModelID = RConstants::eod;
static bool lastValuesValid = false;
static ReconstructSurfaceDialog::Values lastValues;

ReconstructSurfaceDialog::ReconstructSurfaceDialog(uint modelID, const QList<SessionEntityID> &entityIDs, QWidget *parent) :
    QDialog(parent),
    modelID(modelID),
    entityIDs(entityIDs)
{
    QIcon cancelIcon = RIcon::fromFile(":/icons/action/pixmaps/range-cancel.svg");
    QIcon okIcon = RIcon::fromFile(":/icons/action/pixmaps/range-ok.svg");

    this->setWindowTitle(tr("Reconstruct surface"));

    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout(mainLayout);

    this->statistics = this->findStatistics();

    QString message = "<b>" + tr("Retriangulate selected surfaces") + "</b>"
                      + "<ul style=\"margin-top:4px; margin-bottom:4px; -qt-list-indent:1;\">"
                      + "<li>" + tr("Merge coplanar elements.") + "</li>"
                      + "<li>" + tr("Remove nodes which do not define the shape (inside planar regions and on straight edges).") + "</li>"
                      + "<li>" + tr("Remove tiny and sliver elements.") + "</li>"
                      + "</ul>"
                      + tr("Existing nodes are never moved, shared nodes and edges are preserved.");
    QLabel *messageLabel = new QLabel(message);
    messageLabel->setTextFormat(Qt::RichText);
    messageLabel->setWordWrap(true);
    mainLayout->addWidget(messageLabel);

    // Selected surfaces in numbers, so that values below can be compared with them.
    if (this->statistics.nElements > 0)
    {
        QLocale locale;
        QStringList lines;
        lines.append(tr("Elements") + ": " + locale.toString(qulonglong(this->statistics.nElements)));
        lines.append(tr("Size") + ": " + locale.toString(this->statistics.size[0],'g',3)
                     + " × " + locale.toString(this->statistics.size[1],'g',3)
                     + " × " + formatLength(this->statistics.size[2]));
        const std::vector<double> &lengths = this->statistics.edgeLengths;
        if (!lengths.empty())
        {
            lines.append(tr("Edge length") + ": " + locale.toString(lengths.front(),'g',3)
                         + " – " + formatLength(lengths.back())
                         + " (" + tr("median") + " " + formatLength(lengths[lengths.size()/2]) + ")");
        }
        const std::vector<double> &angles = this->statistics.elementAngles;
        if (!angles.empty())
        {
            lines.append(tr("Smallest element angle") + ": " + locale.toString(angles.front(),'f',1) + " °"
                         + " (" + tr("median") + " " + locale.toString(angles[angles.size()/2],'f',1) + " °)");
        }

        QGroupBox *statisticsGroupBox = new QGroupBox(tr("Selected surfaces"));
        mainLayout->addWidget(statisticsGroupBox);
        QVBoxLayout *statisticsLayout = new QVBoxLayout;
        statisticsGroupBox->setLayout(statisticsLayout);
        statisticsLayout->addWidget(new QLabel(lines.join("\n")));
    }

    QFormLayout *formLayout = new QFormLayout;
    mainLayout->addLayout(formLayout);

    // Hint below the value with its effect on selected surfaces.
    auto addHint = [formLayout]() -> QLabel*
    {
        QLabel *hint = new QLabel;
        hint->setForegroundRole(QPalette::PlaceholderText);
        formLayout->addRow(QString(),hint);
        return hint;
    };

    this->angleToleranceSpin = new QDoubleSpinBox;
    this->angleToleranceSpin->setRange(0.0,90.0);
    this->angleToleranceSpin->setDecimals(2);
    this->angleToleranceSpin->setSingleStep(0.5);
    this->angleToleranceSpin->setSuffix(QString(" %1").arg(QChar(0x00B0)));
    this->angleToleranceSpin->setToolTip(tr("Maximum angle between normals of coplanar elements and between directions of collinear edges."));
    formLayout->addRow(tr("Angle tolerance") + ":",this->angleToleranceSpin);
    this->angleToleranceHint = addHint();

    this->distanceToleranceEdit = new ValueLineEdit(0.0,DBL_MAX);
    this->distanceToleranceEdit->setToolTip(tr("Maximum distance of a node from a plane (line) to be considered coplanar (collinear)."));
    formLayout->addRow(tr("Distance tolerance") + ":",this->distanceToleranceEdit);
    this->distanceToleranceHint = addHint();

    this->minEdgeLengthEdit = new ValueLineEdit(0.0,DBL_MAX);
    this->minEdgeLengthEdit->setToolTip(tr("Edges shorter than this are collapsed. Features smaller than this value may be removed."));
    formLayout->addRow(tr("Minimum edge length") + ":",this->minEdgeLengthEdit);
    this->minEdgeLengthHint = addHint();

    this->sliverAngleSpin = new QDoubleSpinBox;
    this->sliverAngleSpin->setRange(0.0,60.0);
    this->sliverAngleSpin->setDecimals(2);
    this->sliverAngleSpin->setSingleStep(1.0);
    this->sliverAngleSpin->setSuffix(QString(" %1").arg(QChar(0x00B0)));
    this->sliverAngleSpin->setToolTip(tr("Elements with smallest angle below this value are considered slivers."));
    formLayout->addRow(tr("Sliver angle") + ":",this->sliverAngleSpin);
    this->sliverAngleHint = addHint();

    this->delaunayCheck = new QCheckBox(tr("Delaunay triangulation"));
    this->delaunayCheck->setToolTip(tr("Finish with Delaunay triangulation of the surface - flip edges whose opposite angles sum to more than 180 degrees, "
                                       "provided the shape is preserved within distance tolerance."));
    formLayout->addRow(this->delaunayCheck);

    this->refineCheck = new QCheckBox(tr("Quality mesh (insert nodes)"));
    this->refineCheck->setToolTip(tr("Insert new nodes (Delaunay refinement) so that elements have smallest angle at least the quality angle "
                                     "and edges are not longer than the maximum edge length. New nodes are placed on the existing surface "
                                     "and on straight feature edges, so the shape is preserved. Edges shared with unselected entities are not split."));
    formLayout->addRow(this->refineCheck);

    this->qualityAngleSpin = new QDoubleSpinBox;
    this->qualityAngleSpin->setRange(0.0,RSurfaceReconstructor::Options::MaxQualityAngle);
    this->qualityAngleSpin->setDecimals(1);
    this->qualityAngleSpin->setSingleStep(1.0);
    this->qualityAngleSpin->setSuffix(QString(" %1").arg(QChar(0x00B0)));
    this->qualityAngleSpin->setToolTip(tr("Target smallest angle of elements. Values above 30 degrees may lead to excessive number of elements."));
    formLayout->addRow(tr("Quality angle") + ":",this->qualityAngleSpin);
    this->qualityAngleHint = addHint();

    this->maxEdgeLengthEdit = new ValueLineEdit(0.0,DBL_MAX);
    this->maxEdgeLengthEdit->setToolTip(tr("Maximum edge length of elements. Zero means no limit."));
    formLayout->addRow(tr("Maximum edge length") + ":",this->maxEdgeLengthEdit);
    this->maxEdgeLengthHint = addHint();

    if (lastValuesValid && lastModelID == modelID)
    {
        this->setValues(lastValues);
    }
    else
    {
        this->resetToDefaults();
    }

    QDialogButtonBox *buttonBox = new QDialogButtonBox;
    mainLayout->addWidget(buttonBox);

    QPushButton *defaultsButton = new QPushButton(tr("Defaults"));
    buttonBox->addButton(defaultsButton,QDialogButtonBox::ResetRole);

    QPushButton *cancelButton = new QPushButton(cancelIcon, tr("Cancel"));
    buttonBox->addButton(cancelButton,QDialogButtonBox::RejectRole);

    QPushButton *okButton = new QPushButton(okIcon, tr("OK"));
    okButton->setDefault(true);
    buttonBox->addButton(okButton,QDialogButtonBox::AcceptRole);

    QObject::connect(defaultsButton,&QPushButton::clicked,this,&ReconstructSurfaceDialog::resetToDefaults);
    QObject::connect(this->refineCheck,&QCheckBox::toggled,this,&ReconstructSurfaceDialog::onRefineToggled);
    QObject::connect(buttonBox,&QDialogButtonBox::rejected,this,&QDialog::reject);
    QObject::connect(buttonBox,&QDialogButtonBox::accepted,this,&QDialog::accept);

    QObject::connect(this->angleToleranceSpin,&QDoubleSpinBox::valueChanged,this,&ReconstructSurfaceDialog::updateHints);
    QObject::connect(this->distanceToleranceEdit,&ValueLineEdit::valueChanged,this,&ReconstructSurfaceDialog::updateHints);
    QObject::connect(this->minEdgeLengthEdit,&ValueLineEdit::valueChanged,this,&ReconstructSurfaceDialog::updateHints);
    QObject::connect(this->sliverAngleSpin,&QDoubleSpinBox::valueChanged,this,&ReconstructSurfaceDialog::updateHints);
    QObject::connect(this->qualityAngleSpin,&QDoubleSpinBox::valueChanged,this,&ReconstructSurfaceDialog::updateHints);
    QObject::connect(this->maxEdgeLengthEdit,&ValueLineEdit::valueChanged,this,&ReconstructSurfaceDialog::updateHints);

    this->updateHints();
}

int ReconstructSurfaceDialog::exec()
{
    int retVal = QDialog::exec();

    if (retVal == QDialog::Accepted)
    {
        lastModelID = this->modelID;
        lastValues = this->getValues();
        lastValuesValid = true;

        RSurfaceReconstructor::Options options;
        options.angleTolerance = R_DEG_TO_RAD(lastValues.angleTolerance);
        options.distanceTolerance = lastValues.distanceTolerance;
        options.minEdgeLength = lastValues.minEdgeLength;
        options.sliverAngle = R_DEG_TO_RAD(lastValues.sliverAngle);
        options.delaunay = lastValues.delaunay;
        options.refine = lastValues.refine;
        options.qualityAngle = R_DEG_TO_RAD(lastValues.qualityAngle);
        options.maxEdgeLength = lastValues.maxEdgeLength;

        ModelActionInput modelActionInput(this->modelID);
        modelActionInput.setReconstructSurface(this->entityIDs,options);

        ModelAction *modelAction = new ModelAction;
        modelAction->setAutoDelete(true);
        modelAction->addAction(modelActionInput);
        RJobManager::getInstance().submit(modelAction);
    }

    return retVal;
}

ReconstructSurfaceDialog::Values ReconstructSurfaceDialog::findDefaultValues() const
{
    RSurfaceReconstructor::Options options;

    Values values;
    values.angleTolerance = R_RAD_TO_DEG(options.angleTolerance);
    values.sliverAngle = R_RAD_TO_DEG(options.sliverAngle);
    values.delaunay = options.delaunay;
    values.refine = options.refine;
    values.qualityAngle = R_RAD_TO_DEG(options.qualityAngle);
    values.maxEdgeLength = options.maxEdgeLength;

    // Same automatic values as the reconstructor uses - relative to the size of selected surfaces.
    double diagonal = this->statistics.diagonal;
    if (diagonal <= 0.0)
    {
        diagonal = 1.0;
    }

    values.distanceTolerance = 1.0e-5 * diagonal;
    values.minEdgeLength = 10.0 * values.distanceTolerance;

    return values;
}

ReconstructSurfaceDialog::Statistics ReconstructSurfaceDialog::findStatistics() const
{
    Statistics statistics;

    const Model &rModel = Application::instance()->getSession()->getModel(this->modelID);

    struct Edge
    {
        uint n1, n2, element;
        bool operator<(const Edge &other) const
        {
            return std::tie(n1,n2,element) < std::tie(other.n1,other.n2,other.element);
        }
    };
    std::vector<Edge> edges;
    std::vector<std::array<double,3>> normals;

    bool firstTime = true;
    double lower[3] = {0.0,0.0,0.0};
    double upper[3] = {0.0,0.0,0.0};
    for (const SessionEntityID &entityID : this->entityIDs)
    {
        if (entityID.getType() != R_ENTITY_GROUP_SURFACE || entityID.getEid() >= rModel.getNSurfaces())
        {
            continue;
        }
        const RSurface &rSurface = rModel.getSurface(entityID.getEid());
        for (uint i=0;i<rSurface.size();i++)
        {
            const RElement &rElement = rModel.getElement(rSurface.get(i));
            for (uint j=0;j<rElement.size();j++)
            {
                const RNode &rNode = rModel.getNode(rElement.getNodeId(j));
                const double p[3] = {rNode.getX(),rNode.getY(),rNode.getZ()};
                for (uint k=0;k<3;k++)
                {
                    lower[k] = firstTime ? p[k] : std::min(lower[k],p[k]);
                    upper[k] = firstTime ? p[k] : std::max(upper[k],p[k]);
                }
                firstTime = false;
            }

            // Only linear triangles are processed by the surface reconstructor.
            if (rElement.getType() != R_ELEMENT_TRI1)
            {
                continue;
            }
            const uint nCorners = 3;

            const uint localID = uint(normals.size());
            std::array<std::array<double,3>,3> c;
            for (uint j=0;j<nCorners;j++)
            {
                const RNode &rNode = rModel.getNode(rElement.getNodeId(j));
                c[j] = {rNode.getX(),rNode.getY(),rNode.getZ()};
            }
            auto sub = [](const std::array<double,3> &a, const std::array<double,3> &b) -> std::array<double,3>
            {
                return {a[0]-b[0],a[1]-b[1],a[2]-b[2]};
            };
            auto norm = [](const std::array<double,3> &a) -> double
            {
                return std::sqrt(a[0]*a[0]+a[1]*a[1]+a[2]*a[2]);
            };

            // Smallest corner angle.
            double minAngle = 180.0;
            for (uint j=0;j<nCorners;j++)
            {
                std::array<double,3> a = sub(c[(j+1)%nCorners],c[j]);
                std::array<double,3> b = sub(c[(j+nCorners-1)%nCorners],c[j]);
                double la = norm(a);
                double lb = norm(b);
                if (la > 0.0 && lb > 0.0)
                {
                    double cosAngle = std::clamp((a[0]*b[0]+a[1]*b[1]+a[2]*b[2])/(la*lb),-1.0,1.0);
                    minAngle = std::min(minAngle,R_RAD_TO_DEG(std::acos(cosAngle)));
                }
                else
                {
                    minAngle = 0.0;
                }
                uint n1 = rElement.getNodeId(j);
                uint n2 = rElement.getNodeId((j+1)%nCorners);
                edges.push_back({std::min(n1,n2),std::max(n1,n2),localID});
            }
            statistics.elementAngles.push_back(minAngle);

            // Element normal.
            std::array<double,3> d1 = sub(c[2],c[0]);
            std::array<double,3> d2 = sub(c[1],c[0]);
            std::array<double,3> n = {d2[1]*d1[2]-d2[2]*d1[1],d2[2]*d1[0]-d2[0]*d1[2],d2[0]*d1[1]-d2[1]*d1[0]};
            double ln = norm(n);
            if (ln > 0.0)
            {
                n = {n[0]/ln,n[1]/ln,n[2]/ln};
            }
            normals.push_back(n);
        }
    }

    statistics.nElements = uint(normals.size());
    for (uint k=0;k<3;k++)
    {
        statistics.size[k] = upper[k] - lower[k];
    }
    statistics.diagonal = std::sqrt(statistics.size[0]*statistics.size[0] +
                                    statistics.size[1]*statistics.size[1] +
                                    statistics.size[2]*statistics.size[2]);

    // Unique edges and angles between normals of elements sharing an edge.
    std::sort(edges.begin(),edges.end());
    for (size_t i=0;i<edges.size();)
    {
        size_t j = i;
        while (j < edges.size() && edges[j].n1 == edges[i].n1 && edges[j].n2 == edges[i].n2)
        {
            j++;
        }
        const RNode &rNode1 = rModel.getNode(edges[i].n1);
        const RNode &rNode2 = rModel.getNode(edges[i].n2);
        statistics.edgeLengths.push_back(rNode1.getDistance(rNode2));
        if (j - i == 2)
        {
            const std::array<double,3> &a = normals[edges[i].element];
            const std::array<double,3> &b = normals[edges[i+1].element];
            double cosAngle = std::clamp(a[0]*b[0]+a[1]*b[1]+a[2]*b[2],-1.0,1.0);
            statistics.neighborAngles.push_back(R_RAD_TO_DEG(std::acos(cosAngle)));
        }
        i = j;
    }

    std::sort(statistics.edgeLengths.begin(),statistics.edgeLengths.end());
    std::sort(statistics.elementAngles.begin(),statistics.elementAngles.end());
    std::sort(statistics.neighborAngles.begin(),statistics.neighborAngles.end());

    return statistics;
}

QString ReconstructSurfaceDialog::formatCount(size_t count, size_t total)
{
    QLocale locale;
    QString text = locale.toString(qulonglong(count)) + " " + tr("of") + " " + locale.toString(qulonglong(total));
    if (total > 0)
    {
        text += " (" + locale.toString(100.0 * double(count) / double(total),'g',2) + " %)";
    }
    return text;
}

QString ReconstructSurfaceDialog::formatLength(double length)
{
    return QLocale().toString(length,'g',3) + " m";
}

void ReconstructSurfaceDialog::updateHints()
{
    const Statistics &s = this->statistics;
    if (s.nElements == 0)
    {
        return;
    }

    // Comparisons are the same as in the surface reconstructor.
    double angleTolerance = this->angleToleranceSpin->value();
    size_t nCoplanar = size_t(std::upper_bound(s.neighborAngles.begin(),s.neighborAngles.end(),angleTolerance) - s.neighborAngles.begin());
    this->angleToleranceHint->setText(tr("Neighboring elements treated as coplanar") + ": " + formatCount(nCoplanar,s.neighborAngles.size()));

    double distanceTolerance = this->distanceToleranceEdit->getValue();
    QString distanceText = tr("Relative to size of selected surfaces") + ": ";
    if (s.diagonal > 0.0)
    {
        distanceText += QLocale().toString(100.0 * distanceTolerance / s.diagonal,'g',2) + " %";
    }
    this->distanceToleranceHint->setText(distanceText);

    double minEdgeLength = this->minEdgeLengthEdit->getValue();
    size_t nShort = size_t(std::upper_bound(s.edgeLengths.begin(),s.edgeLengths.end(),minEdgeLength) - s.edgeLengths.begin());
    this->minEdgeLengthHint->setText(tr("Edges to be collapsed") + ": " + formatCount(nShort,s.edgeLengths.size()));

    double sliverAngle = this->sliverAngleSpin->value();
    size_t nSlivers = size_t(std::lower_bound(s.elementAngles.begin(),s.elementAngles.end(),sliverAngle) - s.elementAngles.begin());
    this->sliverAngleHint->setText(tr("Sliver elements") + ": " + formatCount(nSlivers,s.elementAngles.size()));

    double qualityAngle = this->qualityAngleSpin->value();
    size_t nBad = size_t(std::lower_bound(s.elementAngles.begin(),s.elementAngles.end(),qualityAngle) - s.elementAngles.begin());
    this->qualityAngleHint->setText(tr("Elements with smaller angle now") + ": " + formatCount(nBad,s.elementAngles.size()));

    double maxEdgeLength = this->maxEdgeLengthEdit->getValue();
    if (maxEdgeLength > 0.0)
    {
        size_t nLong = size_t(s.edgeLengths.end() - std::upper_bound(s.edgeLengths.begin(),s.edgeLengths.end(),maxEdgeLength));
        this->maxEdgeLengthHint->setText(tr("Edges longer now") + ": " + formatCount(nLong,s.edgeLengths.size()));
    }
    else
    {
        this->maxEdgeLengthHint->setText(tr("Edge length is not limited."));
    }
}

void ReconstructSurfaceDialog::setValues(const Values &values)
{
    this->angleToleranceSpin->setValue(values.angleTolerance);
    this->distanceToleranceEdit->setValue(values.distanceTolerance);
    this->minEdgeLengthEdit->setValue(values.minEdgeLength);
    this->sliverAngleSpin->setValue(values.sliverAngle);
    this->delaunayCheck->setChecked(values.delaunay);
    this->refineCheck->setChecked(values.refine);
    this->qualityAngleSpin->setValue(values.qualityAngle);
    this->maxEdgeLengthEdit->setValue(values.maxEdgeLength);
    this->onRefineToggled(values.refine);
    this->updateHints();
}

ReconstructSurfaceDialog::Values ReconstructSurfaceDialog::getValues() const
{
    Values values;
    values.angleTolerance = this->angleToleranceSpin->value();
    values.distanceTolerance = this->distanceToleranceEdit->getValue();
    values.minEdgeLength = this->minEdgeLengthEdit->getValue();
    values.sliverAngle = this->sliverAngleSpin->value();
    values.delaunay = this->delaunayCheck->isChecked();
    values.refine = this->refineCheck->isChecked();
    values.qualityAngle = this->qualityAngleSpin->value();
    values.maxEdgeLength = this->maxEdgeLengthEdit->getValue();
    return values;
}

void ReconstructSurfaceDialog::resetToDefaults()
{
    this->setValues(this->findDefaultValues());
}

void ReconstructSurfaceDialog::onRefineToggled(bool checked)
{
    this->qualityAngleSpin->setEnabled(checked);
    this->qualityAngleHint->setEnabled(checked);
    this->maxEdgeLengthEdit->setEnabled(checked);
    this->maxEdgeLengthHint->setEnabled(checked);
}
