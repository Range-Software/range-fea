#ifndef OPEN_MODEL_DIALOG_H
#define OPEN_MODEL_DIALOG_H

#include <QDialog>

//! Ask what to do with models of the session when another model is being opened.
class OpenModelDialog : public QDialog
{
    Q_OBJECT

    public:

        //! User response.
        enum Response
        {
            Cancel = 0,
            Add,
            Replace
        };

    protected:

        //! User response.
        Response response;

    public:

        //! Constructor.
        //! If replaceEnabled is false, models can be only added.
        explicit OpenModelDialog(const QString &fileName, bool replaceEnabled, QWidget *parent = nullptr);

        //! Execute dialog and return user response.
        Response ask();

        //! Return response without asking if the session has no models, otherwise execute the dialog.
        static Response askIfNeeded(const QString &fileName, QWidget *parent);

};

#endif /* OPEN_MODEL_DIALOG_H */
