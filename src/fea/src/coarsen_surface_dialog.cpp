#include <QVBoxLayout>
#include <QFormLayout>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QGroupBox>
#include <QLocale>

#include <algorithm>
#include <cmath>
#include <float.h>

#include <rbl_utils.h>

#include "coarsen_surface_dialog.h"
#include "model_action.h"
#include <rbl_job_manager.h>
#include "application.h"
#include "model.h"
#include "session.h"
#include <rgl_icon.h>

static uint mid = RConstants::eod;
static double edgeLength = RConstants::eps;
static double elementArea = RConstants::eps;

CoarsenSurfaceDialog::CoarsenSurfaceDialog(uint modelID, const QList<SessionEntityID> &entityIDs, QWidget *parent) :
    QDialog(parent),
    modelID(modelID),
    entityIDs(entityIDs)
{
    if (mid != modelID)
    {
        this->findGeometryLimits();
    }

    QIcon cancelIcon = RIcon::fromFile(":/icons/action/pixmaps/range-cancel.svg");
    QIcon okIcon = RIcon::fromFile(":/icons/action/pixmaps/range-ok.svg");

    this->setWindowTitle(tr("Coarsen surface elements"));

    QVBoxLayout *mainLayout = new QVBoxLayout;
    this->setLayout(mainLayout);

    this->statistics = this->findStatistics();

    QString message = "<b>" + tr("Coarsen selected surfaces") + "</b>"
                      + "<ul style=\"margin-top:4px; margin-bottom:4px; -qt-list-indent:1;\">"
                      + "<li>" + tr("Elements with shortest edge shorter than edge length or with area smaller than element area are removed.") + "</li>"
                      + "<li>" + tr("An element is removed by merging the two nodes of its shortest edge.") + "</li>"
                      + "<li>" + tr("This is repeated until no such element can be removed.") + "</li>"
                      + "</ul>"
                      + tr("The shape of the surface may change by a half of edge length. Elements are kept if removing them would damage the surface.");
    QLabel *messageLabel = new QLabel(message);
    messageLabel->setTextFormat(Qt::RichText);
    messageLabel->setWordWrap(true);
    mainLayout->addWidget(messageLabel);

    // Selected surfaces in numbers, so that values below can be compared with them.
    if (!this->statistics.elements.empty())
    {
        QLocale locale;
        const Statistics &s = this->statistics;
        QStringList lines;
        lines.append(tr("Elements") + ": " + locale.toString(qulonglong(s.elements.size())));
        lines.append(tr("Size") + ": " + locale.toString(s.size[0],'g',3)
                     + " × " + locale.toString(s.size[1],'g',3)
                     + " × " + locale.toString(s.size[2],'g',3) + " m");
        lines.append(tr("Shortest element edge") + ": " + locale.toString(s.shortestEdges.front(),'g',3)
                     + " – " + locale.toString(s.shortestEdges.back(),'g',3) + " m"
                     + " (" + tr("median") + " " + locale.toString(s.shortestEdges[s.shortestEdges.size()/2],'g',3) + " m)");
        lines.append(tr("Element area") + ": " + locale.toString(s.areas.front(),'g',3)
                     + " – " + locale.toString(s.areas.back(),'g',3) + " m²"
                     + " (" + tr("median") + " " + locale.toString(s.areas[s.areas.size()/2],'g',3) + " m²)");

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

    this->edgeLengthEdit = new ValueLineEdit(0.0,DBL_MAX);
    this->edgeLengthEdit->setValue(edgeLength);
    this->edgeLengthEdit->setToolTip(tr("Elements with shortest edge shorter than this value are removed."));
    formLayout->addRow(tr("Edge length") + ":",this->edgeLengthEdit);
    this->edgeLengthHint = addHint();

    this->elementAreaEdit = new ValueLineEdit(0.0,DBL_MAX);
    this->elementAreaEdit->setValue(elementArea);
    this->elementAreaEdit->setToolTip(tr("Elements with area smaller than this value are removed."));
    formLayout->addRow(tr("Element area") + ":",this->elementAreaEdit);
    this->elementAreaHint = addHint();

    this->removedHint = new QLabel;
    this->removedHint->setWordWrap(true);
    mainLayout->addWidget(this->removedHint);

    QObject::connect(this->edgeLengthEdit,&ValueLineEdit::valueChanged,this,&CoarsenSurfaceDialog::updateHints);
    QObject::connect(this->elementAreaEdit,&ValueLineEdit::valueChanged,this,&CoarsenSurfaceDialog::updateHints);
    this->updateHints();

    QDialogButtonBox *buttonBox = new QDialogButtonBox;
    mainLayout->addWidget(buttonBox);

    QPushButton *cancelButton = new QPushButton(cancelIcon, tr("Cancel"));
    buttonBox->addButton(cancelButton,QDialogButtonBox::RejectRole);

    QPushButton *okButton = new QPushButton(okIcon, tr("OK"));
    buttonBox->addButton(okButton,QDialogButtonBox::AcceptRole);

    QObject::connect(buttonBox,&QDialogButtonBox::rejected,this,&QDialog::reject);
    QObject::connect(buttonBox,&QDialogButtonBox::accepted,this,&QDialog::accept);
}

int CoarsenSurfaceDialog::exec()
{
    int retVal = QDialog::exec();

    if (retVal == QDialog::Accepted)
    {
        mid = this->modelID;
        edgeLength = this->edgeLengthEdit->getValue();
        elementArea = this->elementAreaEdit->getValue();

        ModelActionInput modelActionInput(this->modelID);
        modelActionInput.setCoarsenSurface(this->entityIDs,this->edgeLengthEdit->getValue(),this->elementAreaEdit->getValue());

        ModelAction *modelAction = new ModelAction;
        modelAction->setAutoDelete(true);
        modelAction->addAction(modelActionInput);
        RJobManager::getInstance().submit(modelAction);
    }

    return retVal;
}

void CoarsenSurfaceDialog::findGeometryLimits()
{
    edgeLength = elementArea = RConstants::eps;

    const Model &rModel = Application::instance()->getSession()->getModel(this->modelID);

    bool firstTime = true;
    for (uint i=0;i<rModel.getNElements();i++)
    {
        const RElement &rElement = rModel.getElement(i);

        if (!R_ELEMENT_TYPE_IS_SURFACE(rElement.getType()))
        {
            continue;
        }

        uint n1, n2;
        double lenght, area;

        if (!rElement.findShortestEdge(rModel.getNodes(),lenght,n1,n2))
        {
            continue;
        }

        if (!rElement.findArea(rModel.getNodes(),area))
        {
            continue;
        }

        if (firstTime)
        {
            edgeLength = lenght;
            elementArea = area;
            firstTime = false;
        }
        else
        {
            edgeLength = std::min(edgeLength,lenght);
            elementArea = std::min(elementArea,area);
        }
    }
}

CoarsenSurfaceDialog::Statistics CoarsenSurfaceDialog::findStatistics() const
{
    Statistics statistics;

    const Model &rModel = Application::instance()->getSession()->getModel(this->modelID);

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
            // Same measures as used by coarsening.
            if (!R_ELEMENT_TYPE_IS_SURFACE(rElement.getType()))
            {
                continue;
            }
            uint n1, n2;
            double length, area;
            if (!rElement.findShortestEdge(rModel.getNodes(),length,n1,n2) || !rElement.findArea(rModel.getNodes(),area))
            {
                continue;
            }
            statistics.elements.push_back({length,area});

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

    for (uint k=0;k<3;k++)
    {
        statistics.size[k] = upper[k] - lower[k];
    }
    for (const std::pair<double,double> &element : statistics.elements)
    {
        statistics.shortestEdges.push_back(element.first);
        statistics.areas.push_back(element.second);
    }
    std::sort(statistics.shortestEdges.begin(),statistics.shortestEdges.end());
    std::sort(statistics.areas.begin(),statistics.areas.end());

    return statistics;
}

QString CoarsenSurfaceDialog::formatCount(size_t count, size_t total)
{
    QLocale locale;
    QString text = locale.toString(qulonglong(count)) + " " + tr("of") + " " + locale.toString(qulonglong(total));
    if (total > 0)
    {
        text += " (" + locale.toString(100.0 * double(count) / double(total),'g',2) + " %)";
    }
    return text;
}

void CoarsenSurfaceDialog::updateHints()
{
    const Statistics &s = this->statistics;
    if (s.elements.empty())
    {
        return;
    }

    QLocale locale;

    // Comparisons are the same as in coarsening (strictly smaller).
    double length = this->edgeLengthEdit->getValue();
    size_t nShort = size_t(std::lower_bound(s.shortestEdges.begin(),s.shortestEdges.end(),length) - s.shortestEdges.begin());
    this->edgeLengthHint->setText(tr("Elements with shorter edge") + ": " + formatCount(nShort,s.elements.size()));

    // Edge of equilateral triangle with given area helps to compare area with edge length.
    double area = this->elementAreaEdit->getValue();
    size_t nSmall = size_t(std::lower_bound(s.areas.begin(),s.areas.end(),area) - s.areas.begin());
    double triangleEdge = std::sqrt(4.0 * area / std::sqrt(3.0));
    this->elementAreaHint->setText(tr("Elements with smaller area") + ": " + formatCount(nSmall,s.elements.size()) + "\n"
                                   + tr("Equilateral triangle with this area has edge") + " " + locale.toString(triangleEdge,'g',3) + " m");

    size_t nRemoved = 0;
    for (const std::pair<double,double> &element : s.elements)
    {
        if (element.first < length || element.second < area)
        {
            nRemoved++;
        }
    }
    this->removedHint->setText(tr("Elements to be removed in first pass") + ": " + formatCount(nRemoved,s.elements.size()) + "\n"
                               + tr("More elements may be removed in later passes, as merged nodes change their neighbors."));
}
