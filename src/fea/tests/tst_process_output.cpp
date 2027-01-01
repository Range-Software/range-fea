#include <QtTest>

#include "process_output.h"

class tst_ProcessOutput : public QObject
{
    Q_OBJECT

    private slots:

        void warningIsNotError()
        {
            ProcessOutput output;
            const QList<ProcessOutput::Part> parts = output.split("WARNING: Inflow differs from outflow.\n  WARNING: Second.\n0x000000016f 	WARNING: Third.\n");
            QCOMPARE(parts.size(),1);
            QCOMPARE(parts[0].type,RMessage::Type::Warning);
            QCOMPARE(parts[0].text.count('\n'),3);
        }

        void otherTextIsError()
        {
            ProcessOutput output;
            for (const QString &text : {QString("ERROR: Failed.\n"),QString("libc++abi: terminating\n"),QString("ERROR: WARNING: text\n")})
            {
                const QList<ProcessOutput::Part> parts = output.split(text);
                QCOMPARE(parts.size(),1);
                QCOMPARE(parts[0].type,RMessage::Type::Error);
                QCOMPARE(parts[0].text,text);
            }
        }

        void mixedChunkIsSplit()
        {
            ProcessOutput output;
            const QList<ProcessOutput::Part> parts = output.split("WARNING: One.\n\nERROR: Two.\nWARNING: Three.\n");
            QCOMPARE(parts.size(),3);
            QCOMPARE(parts[0].type,RMessage::Type::Warning);
            QCOMPARE(parts[0].text,QString("WARNING: One.\n\n"));
            QCOMPARE(parts[1].type,RMessage::Type::Error);
            QCOMPARE(parts[1].text,QString("ERROR: Two.\n"));
            QCOMPARE(parts[2].type,RMessage::Type::Warning);
        }

        void unfinishedLineKeepsType()
        {
            ProcessOutput output;
            QCOMPARE(output.split("WARNING: Matrix solver stop")[0].type,RMessage::Type::Warning);
            const QList<ProcessOutput::Part> parts = output.split("ped.\nERROR: Failed.\n");
            QCOMPARE(parts.size(),2);
            QCOMPARE(parts[0].type,RMessage::Type::Warning);
            QCOMPARE(parts[1].type,RMessage::Type::Error);

            output.split("WARNING: Process was kill");
            output.clear();
            QCOMPARE(output.split("Crashed\n")[0].type,RMessage::Type::Error);
        }

        void emptyChunkHasNoParts()
        {
            ProcessOutput output;
            QVERIFY(output.split(QString()).isEmpty());
        }
};

QTEST_APPLESS_MAIN(tst_ProcessOutput)

#include "tst_process_output.moc"
