#ifndef SCREENSHOT_OPTIONS_DIALOG_H
#define SCREENSHOT_OPTIONS_DIALOG_H

#include <QDialog>
#include <QCheckBox>

#include "screenshot_options.h"

class ScreenShotOptionsDialog : public QDialog
{

    Q_OBJECT

    protected:

        QCheckBox *removeBackgroundCheck;
        QCheckBox *removeInfoBoxesCheck;
        QCheckBox *removeValueRangesCheck;
        QCheckBox *removeLocalAxisCheck;
        QCheckBox *removeGlobalAxisCheck;
        QCheckBox *removeModelDimensionsCheck;
        QCheckBox *cropToContentCheck;

    public:

        //! Constructor.
        explicit ScreenShotOptionsDialog(const ScreenShotOptions &options, QWidget *parent = nullptr);

        //! Return options as set in the dialog.
        ScreenShotOptions getOptions() const;

};

#endif // SCREENSHOT_OPTIONS_DIALOG_H
