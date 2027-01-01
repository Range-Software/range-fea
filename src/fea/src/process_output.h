#ifndef PROCESS_OUTPUT_H
#define PROCESS_OUTPUT_H

#include <QList>
#include <QString>

#include <rbl_message.h>

//! Splits standard error output of the solver process to warnings and errors. Solver prints both there.
class ProcessOutput
{

    public:

        //! Part of the output with one message type.
        struct Part
        {
            //! Warning or error.
            RMessage::Type type;
            //! Text, can contain multiple lines.
            QString text;
        };

    protected:

        //! Type of the line which the last chunk ended with, if it was not finished.
        RMessage::Type unfinishedLineType;
        //! Last chunk ended without the end of line.
        bool unfinishedLine;

    public:

        //! Constructor.
        ProcessOutput();

        //! Forget unfinished line, should be called when new process is started.
        void clear();

        //! Split chunk of the output. Consecutive lines of the same type are joined.
        //! Lines are errors unless they are marked as warnings.
        QList<ProcessOutput::Part> split(const QString &chunk);

};

#endif // PROCESS_OUTPUT_H
