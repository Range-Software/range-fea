#ifndef MODEL_IO_H
#define MODEL_IO_H

#include <QString>

#include "application_settings.h"
#include <rbl_job.h>

class Model;

typedef enum _ModelIOType
{
    MODEL_IO_NONE = 0,
    MODEL_IO_ADD,
    MODEL_IO_SAVE,
    MODEL_IO_OPEN,
    MODEL_IO_UPDATE,
    MODEL_IO_MSH_EXPORT,
    MODEL_IO_MSH_IMPORT,
    MODEL_IO_RAW_EXPORT,
    MODEL_IO_RAW_IMPORT,
    MODEL_IO_STL_ASCII_EXPORT,
    MODEL_IO_STL_BINARY_EXPORT,
    MODEL_IO_STL_IMPORT,
    MODEL_IO_STEP_EXPORT,
    MODEL_IO_STEP_IMPORT,
    MODEL_IO_N_TYPES
} ModelIOType;


class ModelIO : public RJob
{
    Q_OBJECT

    protected:

        //! Type of IO operation.
        ModelIOType  type;
        //! File name.
        QString fileName;
        //! Model ID in case of saving or exporting.
        Model *pModel;
        //! Close all models of the session once the new model is loaded.
        bool replaceModels;

    public:

        explicit ModelIO(ModelIOType    type,
                         const QString &filename,
                         Model         *pModel = nullptr);

        //! Set whether the opened or imported model replaces all models of the session.
        //! If loading fails, models of the session are left as they are.
        void setReplaceModels(bool replaceModels);

        //! Find new model name.
        static QString findNewModelName(const QString &fileName);

        //! Return true if file is located inside the application home directory.
        static bool isInAppHomeDir(const QString &fileName);

        //! Retrieve (opens dialog if necessary) model save filename.
        static QString getModelSaveName(const ApplicationSettings *mainSettings, QWidget *parent, const Model &rModel, bool saveAs = false);

        //! Correct extension of the file name returned by a save dialog which changes only the last part of a double extension.
        //! offeredCompressed and selectedCompressed tell whether *.json.gz was the extension of the offered file name
        //! and of the filter selected in the dialog.
        static QString correctExtension(const QString &fileName, bool offeredCompressed, bool selectedCompressed);

        //! Save model.
        static void save(Model &rModel, const QString &fileName, bool writeRecordFile = true);

        //! Ask user to confirm loading of the model file if its file format version is newer than supported.
        //! Return false if the user declined, true otherwise (also when the version could not be determined).
        static bool confirmFileVersion(const QString &fileName, QWidget *parent);

        //! Open model.
        static void open(Model &rModel, const QString &fileName);

        //! Update model from file.
        static void update(Model &rModel, const QString &fileName);

        //! Export model to MSH.
        static void exportMsh(Model &rModel, const QString &fileName);

        //! Import model from MSH.
        static void importMsh(Model &rModel, const QString &fileName);

        //! Export model to RAW.
        static void exportRaw(Model &rModel, const QString &fileName);

        //! Import model from RAW.
        static void importRaw(Model &rModel, const QString &fileName);

        //! Export model to STL.
        static void exportStl(Model &rModel, const QString &fileName, bool binary = true);

        //! Import model from STL.
        static void importStl(Model &rModel, const QString &fileName);

        //! Export model to STEP.
        static void exportStep(Model &rModel, const QString &fileName);

        //! Import model from STEP.
        static void importStep(Model &rModel, const QString &fileName);

    protected:

        virtual int perform() override final;

        //! Add loaded model to the session, or replace models of the session with it.
        void addToSession(Model &rModel);

};

#endif /* MODEL_IO_H */
