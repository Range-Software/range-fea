#include <QRegularExpression>

#include "process_output.h"

ProcessOutput::ProcessOutput()
    : unfinishedLineType(RMessage::Type::Error)
    , unfinishedLine(false)
{

}

void ProcessOutput::clear()
{
    this->unfinishedLineType = RMessage::Type::Error;
    this->unfinishedLine = false;
}

QList<ProcessOutput::Part> ProcessOutput::split(const QString &chunk)
{
    // Logger puts the prefix in front of the first visible character, optionally behind the thread ID.
    static const QRegularExpression warningPrefix("^\\s*(0x[0-9a-fA-F]+\\s+)?WARNING:");

    QList<ProcessOutput::Part> parts;

    for (qsizetype begin=0;begin<chunk.size();)
    {
        const qsizetype end = chunk.indexOf('\n',begin);
        const QString line = (end < 0) ? chunk.mid(begin) : chunk.mid(begin,end-begin+1);
        begin += line.size();

        RMessage::Type type = RMessage::Type::Error;
        if (this->unfinishedLine)
        {
            type = this->unfinishedLineType;
        }
        else if (warningPrefix.match(line).hasMatch())
        {
            type = RMessage::Type::Warning;
        }
        else if (line.trimmed().isEmpty() && !parts.isEmpty())
        {
            // Empty line belongs to the text above it.
            type = parts.last().type;
        }
        this->unfinishedLineType = type;
        this->unfinishedLine = (end < 0);

        if (!parts.isEmpty() && parts.last().type == type)
        {
            parts.last().text += line;
        }
        else
        {
            parts.append({type,line});
        }
    }

    return parts;
}
