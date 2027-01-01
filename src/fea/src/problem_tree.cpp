#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "problem_tree.h"
#include "acoustic_setup_widget.h"
#include "application.h"
#include "fluid_setup_widget.h"
#include "mesh_setup_widget.h"
#include "modal_setup_widget.h"
#include "particle_setup_widget.h"
#include "problem_task_dialog.h"
#include "radiation_setup_widget.h"
#include "stress_setup_widget.h"
#include "time_solver_setup_widget.h"
#include "session.h"
#include "model.h"
#include "main_window.h"

typedef enum _ProblemTreeColumn
{
    PROBLEM_TREE_COLUMN_1 = 0,
    PROBLEM_TREE_N_COLUMNS
} ProblemTreeColumn;

ProblemTree::ProblemTree(QWidget *parent) :
    QTreeWidget(parent)
{
    this->setColumnCount(PROBLEM_TREE_N_COLUMNS);
    this->setSelectionMode(QAbstractItemView::NoSelection);
    this->setRootIsDecorated(false);
    QTreeWidgetItem* headerItem = new QTreeWidgetItem();
    headerItem->setText(PROBLEM_TREE_COLUMN_1,QString(tr("Problem setup")));
    this->setHeaderItem(headerItem);
    this->setHeaderHidden(true);

    this->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);

    this->populate();

    QObject::connect(Application::instance()->getSession(),
                     &Session::problemSelectionChanged,
                     this,
                     &ProblemTree::onProblemChanged);
    QObject::connect(Application::instance()->getSession(),
                     &Session::modelChanged,
                     this,
                     &ProblemTree::onModelChanged);
    QObject::connect(Application::instance()->getSession(),
                     &Session::modelSelectionChanged,
                     this,
                     &ProblemTree::onModelSelectionChanged);


}

void ProblemTree::populate()
{
    this->clear();

    QList<uint> modelIDs = Application::instance()->getSession()->getSelectedModelIDs();

    if (modelIDs.size() == 0)
    {
        QTreeWidgetItem *item = new QTreeWidgetItem(this);
        item->setText(PROBLEM_TREE_COLUMN_1,tr("No model is selected!"));
        item->setForeground(PROBLEM_TREE_COLUMN_1,QColor(Qt::red));
        return;
    }
    else if (modelIDs.size() > 1)
    {
        QTreeWidgetItem *item = new QTreeWidgetItem(this);
        item->setText(PROBLEM_TREE_COLUMN_1,tr("Multiple models are selected!"));
        item->setForeground(PROBLEM_TREE_COLUMN_1,QColor(Qt::red));
        return;
    }

    const Model &rModel = Application::instance()->getSession()->getModel(modelIDs[0]);

    if (rModel.getProblemTaskTree().getProblemTypeMask() == R_PROBLEM_NONE)
    {
        this->populateNoProblem(modelIDs[0]);
        return;
    }

    if (RProblem::getTimeSolverEnabled(rModel.getProblemTaskTree().getProblemTypeMask()))
    {
        QTreeWidgetItem *itemTimeSolver = new QTreeWidgetItem(this);
        TimeSolverSetupWidget *timeSolverWidget = new TimeSolverSetupWidget(rModel.getTimeSolver());
        this->setItemWidget(itemTimeSolver,PROBLEM_TREE_COLUMN_1,timeSolverWidget);
        QObject::connect(timeSolverWidget,&TimeSolverSetupWidget::changed,this,&ProblemTree::onTimeSolverChanged);
    }

    if ((rModel.getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_STRESS) &&
        RProblem::getTimeSolverEnabled(rModel.getProblemTaskTree().getProblemTypeMask()))
    {
        QTreeWidgetItem *stressSetup = new QTreeWidgetItem(this);
        this->stressSetupWidget = new StressSetupWidget(rModel.getProblemSetup().getStressSetup());
        this->stressSetupWidget->setEnabled(rModel.getTimeSolver().getEnabled());
        this->setItemWidget(stressSetup,PROBLEM_TREE_COLUMN_1,this->stressSetupWidget);
        QObject::connect(this->stressSetupWidget,&StressSetupWidget::changed,this,&ProblemTree::onStressSetupChanged);
    }

    if (rModel.getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_STRESS_MODAL)
    {
        QTreeWidgetItem *modalSetup = new QTreeWidgetItem(this);
        ModalSetupWidget *modalSetupWidget = new ModalSetupWidget(rModel.getProblemSetup().getModalSetup());
        this->setItemWidget(modalSetup,PROBLEM_TREE_COLUMN_1,modalSetupWidget);
        QObject::connect(modalSetupWidget,&ModalSetupWidget::changed,this,&ProblemTree::onModalSetupChanged);
    }

    if (rModel.getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_ACOUSTICS)
    {
        QTreeWidgetItem *acousticSetup = new QTreeWidgetItem(this);
        AcousticSetupWidget *acousticSetupWidget = new AcousticSetupWidget(rModel.getProblemSetup().getAcousticSetup());
        this->setItemWidget(acousticSetup,PROBLEM_TREE_COLUMN_1,acousticSetupWidget);
        QObject::connect(acousticSetupWidget,&AcousticSetupWidget::changed,this,&ProblemTree::onAcousticSetupChanged);
    }

    if (rModel.getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_FLUID)
    {
        QTreeWidgetItem *fluidSetup = new QTreeWidgetItem(this);
        FluidSetupWidget *fluidSetupWidget = new FluidSetupWidget(rModel.getProblemSetup().getFluidSetup());
        this->setItemWidget(fluidSetup,PROBLEM_TREE_COLUMN_1,fluidSetupWidget);
        QObject::connect(fluidSetupWidget,&FluidSetupWidget::changed,this,&ProblemTree::onFluidSetupChanged);
    }

    if (rModel.getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_FLUID_PARTICLE)
    {
        QTreeWidgetItem *particleSetup = new QTreeWidgetItem(this);
        ParticleSetupWidget *particleSetupWidget = new ParticleSetupWidget(rModel.getProblemSetup().getParticleSetup());
        this->setItemWidget(particleSetup,PROBLEM_TREE_COLUMN_1,particleSetupWidget);
        QObject::connect(particleSetupWidget,&ParticleSetupWidget::changed,this,&ProblemTree::onParticleSetupChanged);
    }

    if (rModel.getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_RADIATIVE_HEAT)
    {
        QString vfFileName = rModel.buildDataFileName(RViewFactorMatrix::getDefaultFileExtension(true),rModel.getTimeSolver().getEnabled());

        QTreeWidgetItem *itemRadiationSetup = new QTreeWidgetItem(this);
        RadiationSetupWidget *radiationSetupWidget = new RadiationSetupWidget(rModel.getProblemSetup().getRadiationSetup(),vfFileName);
        this->setItemWidget(itemRadiationSetup,PROBLEM_TREE_COLUMN_1,radiationSetupWidget);
        QObject::connect(radiationSetupWidget,&RadiationSetupWidget::changed,this,&ProblemTree::onRadiationSetupChanged);
    }

    if (rModel.getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_MESH)
    {
        QTreeWidgetItem *meshSetup = new QTreeWidgetItem(this);
        MeshSetupWidget *meshSetupWidget = new MeshSetupWidget(rModel.getProblemSetup().getMeshSetup(),
                                                               RProblem::getVariableTypes(rModel.getProblemTaskTree().getProblemTypeMask()));
        this->setItemWidget(meshSetup,PROBLEM_TREE_COLUMN_1,meshSetupWidget);
        QObject::connect(meshSetupWidget,&MeshSetupWidget::changed,this,&ProblemTree::onMeshSetupChanged);
    }
}

bool ProblemTree::hasSettings(RProblemTypeMask problemTypeMask)
{
    return RProblem::getTimeSolverEnabled(problemTypeMask) ||
           (problemTypeMask & (R_PROBLEM_STRESS_MODAL | R_PROBLEM_ACOUSTICS | R_PROBLEM_FLUID | R_PROBLEM_FLUID_PARTICLE | R_PROBLEM_RADIATIVE_HEAT | R_PROBLEM_MESH));
}

void ProblemTree::populateNoProblem(uint modelID)
{
    QWidget *widget = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout;
    widget->setLayout(layout);

    QLabel *label = new QLabel(tr("No problem is selected for this model."));
    label->setWordWrap(true);
    layout->addWidget(label);

    QPushButton *button = new QPushButton(tr("Select problem"));
    layout->addWidget(button);

    QTreeWidgetItem *item = new QTreeWidgetItem(this);
    this->setItemWidget(item,PROBLEM_TREE_COLUMN_1,widget);

    // Queued because accepting the dialog repopulates this tree, which removes the button.
    QObject::connect(button,&QPushButton::clicked,this,[this,modelID]()
    {
        ProblemTaskDialog problemTaskDialog(modelID,Application::instance()->getMainWindow());
        problemTaskDialog.exec();
    },Qt::QueuedConnection);
}

void ProblemTree::onModelChanged(uint)
{
    this->populate();
}

void ProblemTree::onProblemChanged(uint)
{
    this->populate();
}

void ProblemTree::onModelSelectionChanged(uint)
{
    this->populate();
}

void ProblemTree::onTimeSolverChanged(const RTimeSolver &timeSolver)
{
    if (this->stressSetupWidget)
    {
        this->stressSetupWidget->setEnabled(timeSolver.getEnabled());
    }

    QList<uint> modelIDs = Application::instance()->getSession()->getSelectedModelIDs();

    for (int i=0;i<modelIDs.size();i++)
    {
        Model &rModel = Application::instance()->getSession()->getModel(modelIDs[i]);
        const bool wasTransient = rModel.getTimeSolver().getEnabled();

        rModel.setTimeSolver(timeSolver);

        // Iterations left at their default follow the time solver: steady-state
        // solve takes many of them, a time step only few.
        RProblemTaskItem &rTaskTree = rModel.getProblemTaskTree();
        const RProblemTypeMask problemTypeMask = rTaskTree.getProblemTypeMask();
        if (wasTransient != timeSolver.getEnabled() &&
            rTaskTree.hasDefaultLayout() &&
            rTaskTree.getNIterations() == RProblemTaskItem::getDefaultNIterations(problemTypeMask,wasTransient))
        {
            rTaskTree.setNIterations(RProblemTaskItem::getDefaultNIterations(problemTypeMask,timeSolver.getEnabled()));
        }

        Application::instance()->getSession()->setProblemChanged(modelIDs[i]);
    }
}

void ProblemTree::onModalSetupChanged(const RModalSetup &modalSetup)
{
    QList<uint> modelIDs = Application::instance()->getSession()->getSelectedModelIDs();

    for (int i=0;i<modelIDs.size();i++)
    {
        Application::instance()->getSession()->getModel(modelIDs[i]).getProblemSetup().setModalSetup(modalSetup);
        Application::instance()->getSession()->setProblemChanged(modelIDs[i]);
    }
}

void ProblemTree::onAcousticSetupChanged(const RAcousticSetup &acousticSetup)
{
    QList<uint> modelIDs = Application::instance()->getSession()->getSelectedModelIDs();

    for (int i=0;i<modelIDs.size();i++)
    {
        Application::instance()->getSession()->getModel(modelIDs[i]).getProblemSetup().setAcousticSetup(acousticSetup);
        Application::instance()->getSession()->setProblemChanged(modelIDs[i]);
    }
}

void ProblemTree::onFluidSetupChanged(const RFluidSetup &fluidSetup)
{
    QList<uint> modelIDs = Application::instance()->getSession()->getSelectedModelIDs();

    for (int i=0;i<modelIDs.size();i++)
    {
        Application::instance()->getSession()->getModel(modelIDs[i]).getProblemSetup().setFluidSetup(fluidSetup);
        Application::instance()->getSession()->setProblemChanged(modelIDs[i]);
    }
}

void ProblemTree::onParticleSetupChanged(const RParticleSetup &particleSetup)
{
    QList<uint> modelIDs = Application::instance()->getSession()->getSelectedModelIDs();

    for (int i=0;i<modelIDs.size();i++)
    {
        Application::instance()->getSession()->getModel(modelIDs[i]).getProblemSetup().setParticleSetup(particleSetup);
        Application::instance()->getSession()->setProblemChanged(modelIDs[i]);
    }
}

void ProblemTree::onStressSetupChanged(const RStressSetup &stressSetup)
{
    QList<uint> modelIDs = Application::instance()->getSession()->getSelectedModelIDs();

    for (int i=0;i<modelIDs.size();i++)
    {
        Application::instance()->getSession()->getModel(modelIDs[i]).getProblemSetup().setStressSetup(stressSetup);
        Application::instance()->getSession()->setProblemChanged(modelIDs[i]);
    }
}

void ProblemTree::onRadiationSetupChanged(const RRadiationSetup &radiationSetup)
{
    QList<uint> modelIDs = Application::instance()->getSession()->getSelectedModelIDs();

    for (int i=0;i<modelIDs.size();i++)
    {
        Application::instance()->getSession()->getModel(modelIDs[i]).getProblemSetup().setRadiationSetup(radiationSetup);
        Application::instance()->getSession()->setProblemChanged(modelIDs[i]);
    }
}

void ProblemTree::onMeshSetupChanged(const RMeshSetup &meshSetup)
{
    QList<uint> modelIDs = Application::instance()->getSession()->getSelectedModelIDs();

    for (int i=0;i<modelIDs.size();i++)
    {
        Application::instance()->getSession()->getModel(modelIDs[i]).getProblemSetup().setMeshSetup(meshSetup);
        Application::instance()->getSession()->setProblemChanged(modelIDs[i]);
    }
}
