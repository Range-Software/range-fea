#include <QVBoxLayout>
#include <QFormLayout>
#include <QIcon>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QGroupBox>
#include <QLocale>

#include <algorithm>
#include <cmath>
#include <float.h>

#include <rbl_utils.h>
#include <rbl_job_manager.h>
#include <rml_surface_remesher.h>
#include <rgl_icon.h>

#include "remesh_surface_dialog.h"
#include "model_action.h"
#include "application.h"
#include "application_settings.h"
#include "model.h"
#include "session.h"

// Last used values (per model).
static uint lastModelID = RConstants::eod;
static bool lastValuesValid = false;
static RemeshSurfaceDialog::Values lastValues;

RemeshSurfaceDialog::RemeshSurfaceDialog(uint modelID, const QList<SessionEntityID> &entityIDs, QWidget *parent) :
    QDialog(parent),
    modelID(modelID),
    entityIDs(entityIDs),
    diagonal(0.0)
{
    QIcon cancelIcon = RIcon::fromFile(":/icons/action/pixmaps/range-cancel.svg");
    QIcon okIcon = RIcon::fromFile(":/icons/action/pixmaps/range-ok.svg");

    this->setWindowTitle(tr("Remesh surface"));

    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout(mainLayout);

    QString message = "<b>" + tr("Remesh selected surfaces") + "</b>"
                      + "<ul style=\"margin-top:4px; margin-bottom:4px; -qt-list-indent:1;\">"
                      + "<li>" + tr("Replace elements with well shaped ones, small in curved areas and large in flat areas.") + "</li>"
                      + "<li>" + tr("Remove sliver elements, also on curved surfaces.") + "</li>"
                      + "</ul>"
                      + tr("Nodes are moved along the surface. Sharp edges, borders of surfaces and shared nodes are preserved.");
    QLabel *messageLabel = new QLabel(message);
    messageLabel->setTextFormat(Qt::RichText);
    messageLabel->setWordWrap(true);
    mainLayout->addWidget(messageLabel);

    // Selected surfaces in numbers.
    const Model &rModel = Application::instance()->getSession()->getModel(this->modelID);
    const double sliverAngle = R_DEG_TO_RAD(Application::instance()->getApplicationSettings()->getSliverAngle());
    uint nElements = 0;
    uint nSlivers = 0;
    double lower[3] = {0.0,0.0,0.0};
    double upper[3] = {0.0,0.0,0.0};
    bool firstTime = true;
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
            // Only linear triangles are processed by the surface remesher.
            if (rElement.getType() != R_ELEMENT_TRI1)
            {
                continue;
            }
            nElements++;
            if (RModel::isSliverAngle(rModel.findElementMinAngle(rSurface.get(i)),sliverAngle))
            {
                nSlivers++;
            }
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
        }
    }
    this->diagonal = std::hypot(upper[0]-lower[0],upper[1]-lower[1],upper[2]-lower[2]);

    QLocale locale;
    QStringList lines;
    lines.append(tr("Elements") + ": " + locale.toString(nElements));
    lines.append(tr("Sliver elements") + ": " + locale.toString(nSlivers));
    lines.append(tr("Size") + ": " + locale.toString(upper[0]-lower[0],'g',3)
                 + " × " + locale.toString(upper[1]-lower[1],'g',3)
                 + " × " + locale.toString(upper[2]-lower[2],'g',3) + " m");

    QGroupBox *statisticsGroupBox = new QGroupBox(tr("Selected surfaces"));
    mainLayout->addWidget(statisticsGroupBox);
    QVBoxLayout *statisticsLayout = new QVBoxLayout;
    statisticsGroupBox->setLayout(statisticsLayout);
    statisticsLayout->addWidget(new QLabel(lines.join("\n")));

    QFormLayout *formLayout = new QFormLayout;
    mainLayout->addLayout(formLayout);

    this->minEdgeLengthEdit = new ValueLineEdit(0.0,DBL_MAX);
    this->minEdgeLengthEdit->setToolTip(tr("Target edge length in strongly curved areas."));
    formLayout->addRow(tr("Minimum edge length") + " [m]:",this->minEdgeLengthEdit);

    this->maxEdgeLengthEdit = new ValueLineEdit(0.0,DBL_MAX);
    this->maxEdgeLengthEdit->setToolTip(tr("Target edge length in flat areas."));
    formLayout->addRow(tr("Maximum edge length") + " [m]:",this->maxEdgeLengthEdit);

    this->maxDeviationEdit = new ValueLineEdit(0.0,DBL_MAX);
    this->maxDeviationEdit->setToolTip(tr("Maximum distance between the original and the new surface. Smaller values give more elements in curved areas."));
    formLayout->addRow(tr("Maximum deviation") + " [m]:",this->maxDeviationEdit);

    this->maxDeviationHint = new QLabel;
    this->maxDeviationHint->setForegroundRole(QPalette::PlaceholderText);
    formLayout->addRow(QString(),this->maxDeviationHint);

    this->featureAngleSpin = new QDoubleSpinBox;
    this->featureAngleSpin->setRange(1.0,180.0);
    this->featureAngleSpin->setDecimals(1);
    this->featureAngleSpin->setSingleStep(5.0);
    this->featureAngleSpin->setSuffix(QString(" %1").arg(QChar(0x00B0)));
    this->featureAngleSpin->setToolTip(tr("Edges with larger angle between normals of neighboring elements are preserved."));
    formLayout->addRow(tr("Feature angle") + ":",this->featureAngleSpin);

    QObject::connect(this->maxDeviationEdit,&ValueLineEdit::valueChanged,this,&RemeshSurfaceDialog::updateHint);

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

    QObject::connect(defaultsButton,&QPushButton::clicked,this,&RemeshSurfaceDialog::resetToDefaults);
    QObject::connect(buttonBox,&QDialogButtonBox::rejected,this,&QDialog::reject);
    QObject::connect(buttonBox,&QDialogButtonBox::accepted,this,&QDialog::accept);
}

int RemeshSurfaceDialog::exec()
{
    int retVal = QDialog::exec();

    if (retVal == QDialog::Accepted)
    {
        lastModelID = this->modelID;
        lastValues = this->getValues();
        lastValuesValid = true;

        RSurfaceRemesher::Options options;
        options.minEdgeLength = lastValues.minEdgeLength;
        options.maxEdgeLength = lastValues.maxEdgeLength;
        options.maxDeviation = lastValues.maxDeviation;
        options.featureAngle = R_DEG_TO_RAD(lastValues.featureAngle);

        ModelActionInput modelActionInput(this->modelID);
        modelActionInput.setRemeshSurface(this->entityIDs,options);

        ModelAction *modelAction = new ModelAction;
        modelAction->setAutoDelete(true);
        modelAction->addAction(modelActionInput);
        RJobManager::getInstance().submit(modelAction);
    }

    return retVal;
}

void RemeshSurfaceDialog::setValues(const Values &values)
{
    this->minEdgeLengthEdit->setValue(values.minEdgeLength);
    this->maxEdgeLengthEdit->setValue(values.maxEdgeLength);
    this->maxDeviationEdit->setValue(values.maxDeviation);
    this->featureAngleSpin->setValue(values.featureAngle);
    this->updateHint();
}

RemeshSurfaceDialog::Values RemeshSurfaceDialog::getValues() const
{
    Values values;
    values.minEdgeLength = this->minEdgeLengthEdit->getValue();
    values.maxEdgeLength = this->maxEdgeLengthEdit->getValue();
    values.maxDeviation = this->maxDeviationEdit->getValue();
    values.featureAngle = this->featureAngleSpin->value();
    return values;
}

void RemeshSurfaceDialog::resetToDefaults()
{
    // Same automatic values as the surface remesher uses - relative to the size of selected surfaces.
    RSurfaceRemesher::Options options;
    options.resolve(this->diagonal);
    this->setValues({options.minEdgeLength,options.maxEdgeLength,options.maxDeviation,R_RAD_TO_DEG(options.featureAngle)});
}

void RemeshSurfaceDialog::updateHint()
{
    QString text;
    if (this->diagonal > 0.0)
    {
        text = tr("Relative to size of selected surfaces") + ": "
             + QLocale().toString(100.0 * this->maxDeviationEdit->getValue() / this->diagonal,'g',2) + " %";
    }
    this->maxDeviationHint->setText(text);
}
