#ifndef PROBLEM_TREE_H
#define PROBLEM_TREE_H

#include <QPointer>
#include <QTreeWidget>

#include <rml_problem.h>

#include <rgl_file_chooser_button.h>

class StressSetupWidget;

class ProblemTree : public QTreeWidget
{

    Q_OBJECT

    protected:

        //! Stress setup widget (enabled only if time solver is enabled).
        QPointer<StressSetupWidget> stressSetupWidget;

    public:

        //! Constructor.
        explicit ProblemTree(QWidget *parent = nullptr);

        //! Return true if the tree shows any settings for given problem types.
        static bool hasSettings(RProblemTypeMask problemTypeMask);

    protected:

        //! Show button for selecting a problem for given model.
        void populateNoProblem(uint modelID);

    protected slots:

        //! Populate.
        void populate();

        //! Model has changed.
        void onModelChanged(uint);

        //! Problem has changed.
        void onProblemChanged(uint);

        //! Model selection has changed.
        void onModelSelectionChanged(uint);

        //! Time solver has changed.
        void onTimeSolverChanged(const RTimeSolver &timeSolver);

        //! Modal setup has changed.
        void onModalSetupChanged(const RModalSetup &modalSetup);

        //! Acoustic setup has changed.
        void onAcousticSetupChanged(const RAcousticSetup &acousticSetup);

        //! Fluid setup has changed.
        void onFluidSetupChanged(const RFluidSetup &fluidSetup);

        //! Particle setup has changed.
        void onParticleSetupChanged(const RParticleSetup &particleSetup);

        //! Stress setup has changed.
        void onStressSetupChanged(const RStressSetup &stressSetup);

        //! Radiation setup has changed.
        void onRadiationSetupChanged(const RRadiationSetup &radiationSetup);

        //! Mesh setup has changed.
        void onMeshSetupChanged(const RMeshSetup &meshSetup);

};

#endif // PROBLEM_TREE_H
