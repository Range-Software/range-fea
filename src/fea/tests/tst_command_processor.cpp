#include <QAbstractItemView>
#include <QCompleter>
#include <QFile>
#include <QLabel>
#include <QLineEdit>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

#include <rgl_action_history.h>
#include <rgl_action_list.h>
#include <rgl_command_line_widget.h>
#include <rgl_command_processor.h>

class tst_CommandProcessor : public QObject
{
    Q_OBJECT

    private:

        static QList<RAction::Definition> definitions()
        {
            const RAction::PointerToMemberTrigger trigger = &RAction::enable;
            const RAction::PointerToMemberToggle toggle = &QAction::setIconVisibleInMenu;
            return {
                RAction::definition(),
                RAction::definition("Model","model-open","File","OpenModel","Open model","","","",trigger),
                RAction::definition("Geometry","geometry-surface_mark","Geometry::Surface","MarkSurface","Mark surface","","","",trigger),
                RAction::definition("AI","ai-chat","Ai","AiChat","AI chat","","","",toggle)
            };
        }

    private slots:

        void process_data()
        {
            QTest::addColumn<QString>("command");
            QTest::addColumn<RCommandProcessor::Result>("result");
            QTest::addColumn<int>("position");

            QTest::newRow("top level") << "File::OpenModel" << RCommandProcessor::Result::Executed << 1;
            QTest::newRow("nested") << "Geometry::Surface::MarkSurface" << RCommandProcessor::Result::Executed << 2;
            QTest::newRow("prompt") << ">File::OpenModel" << RCommandProcessor::Result::Executed << 1;
            QTest::newRow("white space") << " > File::OpenModel\n" << RCommandProcessor::Result::Executed << 1;
            QTest::newRow("letter case") << "file::openmodel" << RCommandProcessor::Result::Executed << 1;
            QTest::newRow("checkable") << "Ai::AiChat" << RCommandProcessor::Result::Executed << 3;
            QTest::newRow("empty") << "  " << RCommandProcessor::Result::Empty << -1;
            QTest::newRow("prompt only") << ">" << RCommandProcessor::Result::Empty << -1;
            QTest::newRow("without class") << "OpenModel" << RCommandProcessor::Result::Unknown << -1;
            QTest::newRow("wrong class") << "Geometry::MarkSurface" << RCommandProcessor::Result::Unknown << -1;
            QTest::newRow("class only") << "File" << RCommandProcessor::Result::Unknown << -1;
        }

        void process()
        {
            QFETCH(QString,command);
            QFETCH(RCommandProcessor::Result,result);
            QFETCH(int,position);

            RActionList actionList(definitions());
            RCommandProcessor processor(&actionList);
            QSignalSpy spy(&actionList,&RActionList::actionAboutToExecute);

            QCOMPARE(processor.process(command),result);
            QCOMPARE(RCommandProcessor::getErrorMessage(result,command).isEmpty(),result != RCommandProcessor::Result::Unknown);
            QCOMPARE(spy.count(),position < 0 ? 0 : 1);
            if (position >= 0)
            {
                QCOMPARE(spy.at(0).at(0).value<const RAction*>(),static_cast<const RAction*>(actionList.getAction(uint(position))));
            }
        }

        void disabledActionIsNotExecuted()
        {
            RActionList actionList(definitions());
            RCommandProcessor processor(&actionList);
            QSignalSpy spy(&actionList,&RActionList::actionAboutToExecute);
            actionList.getAction(1u)->setEnabled(false);

            QCOMPARE(processor.process("File::OpenModel"),RCommandProcessor::Result::Unavailable);
            QCOMPARE(spy.count(),0);
        }

        void commandsDoNotContainSeparator()
        {
            RActionList actionList(definitions());
            QCOMPARE(RCommandProcessor(&actionList).findCommands(),
                     QStringList({"Ai::AiChat","File::OpenModel","Geometry::Surface::MarkSurface"}));
        }

        void history()
        {
            QTemporaryDir dir;
            const QString fileName = dir.filePath("history.log");
            RActionList actionList(definitions());
            RActionHistory history(fileName);
            QObject::connect(&actionList,&RActionList::actionAboutToExecute,&history,&RActionHistory::record);

            actionList.getAction(1u)->trigger();
            actionList.getAction(3u)->trigger();
            // Changed by the application, not executed.
            actionList.getAction(3u)->setChecked(false);
            actionList.getAction(2u)->trigger();

            QFile file(fileName);
            QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
            const QStringList lines = QString::fromUtf8(file.readAll()).split('\n');
            QCOMPARE(lines.size(),4);
            const QRegularExpression time("^\\d{4}-\\d\\d-\\d\\d \\d\\d:\\d\\d:\\d\\d ");
            QVERIFY(time.match(lines.at(0)).hasMatch());
            QVERIFY(lines.at(0).endsWith(" File::OpenModel"));
            QVERIFY(lines.at(1).endsWith(" Ai::AiChat"));
            QVERIFY(lines.at(2).endsWith(" Geometry::Surface::MarkSurface"));
            QVERIFY(lines.at(3).isEmpty());
        }

        void commandLine()
        {
            RActionList actionList(definitions());
            QSignalSpy spy(&actionList,&RActionList::actionAboutToExecute);
            RCommandLineWidget widget(&actionList);
            widget.show();
            QVERIFY(QTest::qWaitForWindowExposed(&widget));
            QLineEdit *lineEdit = widget.findChild<QLineEdit*>();
            lineEdit->setFocus();

            QTest::keyClicks(lineEdit,"File::OpenModel");
            QTest::keyClick(lineEdit,Qt::Key_Return);
            QTRY_COMPARE(spy.count(),1);
            QVERIFY(lineEdit->text().isEmpty());

            // Failed command stays in the line and its reason is shown.
            QTest::keyClicks(lineEdit,"File::Nothing");
            QTest::keyClick(lineEdit,Qt::Key_Return);
            auto messageShown = [&widget]()
            {
                const QList<QLabel*> labels = widget.findChildren<QLabel*>();
                return std::any_of(labels.begin(),labels.end(),[](const QLabel *label) { return label->text().contains("File::Nothing"); });
            };
            QTRY_VERIFY(messageShown());
            QCOMPARE(spy.count(),1);
            QCOMPARE(lineEdit->text(),QString("File::Nothing"));

            QTest::keyClick(lineEdit,Qt::Key_Up);
            QCOMPARE(lineEdit->text(),QString("File::Nothing"));
            QVERIFY(!messageShown());
            QTest::keyClick(lineEdit,Qt::Key_Up);
            QCOMPARE(lineEdit->text(),QString("File::OpenModel"));
            QTest::keyClick(lineEdit,Qt::Key_Up);
            QCOMPARE(lineEdit->text(),QString("File::OpenModel"));
            QTest::keyClick(lineEdit,Qt::Key_Down);
            QTest::keyClick(lineEdit,Qt::Key_Down);
            QVERIFY(lineEdit->text().isEmpty());
        }

        void commandLineCompletion()
        {
            RActionList actionList(definitions());
            QSignalSpy spy(&actionList,&RActionList::actionAboutToExecute);
            RCommandLineWidget widget(&actionList);
            widget.show();
            QVERIFY(QTest::qWaitForWindowExposed(&widget));
            QLineEdit *lineEdit = widget.findChild<QLineEdit*>();
            lineEdit->setFocus();

            QTest::keyClicks(lineEdit,"mark");
            QWidget *popup = lineEdit->completer()->popup();
            QTRY_VERIFY(popup->isVisible());
            QTest::keyClick(popup,Qt::Key_Down);
            QCOMPARE(lineEdit->text(),QString("Geometry::Surface::MarkSurface"));
            QTest::keyClick(popup,Qt::Key_Return);
            QTRY_COMPARE(spy.count(),1);
            QVERIFY(lineEdit->text().isEmpty());
        }
};

QTEST_MAIN(tst_CommandProcessor)

#include "tst_command_processor.moc"
