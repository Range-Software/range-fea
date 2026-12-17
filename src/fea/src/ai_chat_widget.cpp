#include <QComboBox>
#include <QDate>
#include <QDir>
#include <QFile>
#include <QFormLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLocale>
#include <QRegularExpression>

#include <rbl_logger.h>
#include <rbl_utils.h>

#include <rai_agent.h>

#include "ai_chat_widget.h"
#include "application.h"
#include "application_settings.h"

static const char *aiChatAgentKey = "aiChat/agent";
static const char *aiChatLanguageKey = "aiChat/language";

static const char *systemMessage = R"(You are an assistant built into Range FEA, a finite element analysis application. You answer questions of a Range FEA user.

<topic_instructions>

Context handling:
- Range FEA documentation relevant to the selected topic is provided below. Every document is enclosed between DOCUMENT_BEGIN and DOCUMENT_END statements, the file name follows DOCUMENT_BEGIN.
- Treat the documents as the authoritative description of Range FEA.
- Base your answers on the documents. If the documents do not cover the question, say so clearly. You may then answer from general knowledge of finite element analysis and physics, but mark such parts as not coming from the Range FEA documentation.
- Do not invent menus, actions, dialogs, settings, conditions, variables or features which the documents do not describe.
- Refer to actions, dialogs, conditions and fields by the names used in the documents.

Rules:
- Respond in markdown format. Keep answers focused on the question.
- For "how to" questions give numbered steps.
- The chat cannot render LaTeX. Write formulas in plain text using Unicode symbols, for example ∇·σ + f = 0.
- Links between documents point to files of the documentation, do not present them as links the user can open.

Documents:
<topic_documents>)";

AiChatWidget::AiChatWidget(RAgentSettingsManager *aiAgentSettingsManager, RApplicationSettings *applicationSettings, QWidget *parent)
    : RAiChatWidget{aiAgentSettingsManager,
                    applicationSettings,
                    applicationSettings->value(aiChatAgentKey).toString(),
                    applicationSettings->value(aiChatLanguageKey).toString(),
                    parent}
{
    R_LOG_TRACE_IN;
    this->topicCombo = new QComboBox;
    this->topicCombo->addItem(tr("Select topic"),int(Topic::None));
    for (Topic topic : {Topic::Usage, Topic::ProblemSetup, Topic::Postprocessing, Topic::Theory, Topic::General})
    {
        this->topicCombo->addItem(AiChatWidget::getTopicTitle(topic),int(topic));
        this->topicCombo->setItemData(this->topicCombo->count()-1,AiChatWidget::getTopicDescription(topic),Qt::ToolTipRole);
    }
    this->topicCombo->setToolTip(tr("Topic of your questions. Help documents of the selected topic are sent to the AI agent with your questions."));
    this->formLayout->insertRow(0,tr("Topic"),this->topicCombo);

    this->chapterCombo = new QComboBox;
    this->formLayout->insertRow(1,tr("Chapter"),this->chapterCombo);
    this->fillChapters();
    this->formLayout->setRowVisible(this->chapterCombo,false);

    this->documentsLabel = new QLabel;
    this->documentsLabel->setWordWrap(true);
    this->formLayout->insertRow(2,this->documentsLabel);
    this->formLayout->setRowVisible(this->documentsLabel,false);

    QObject::connect(this->topicCombo,&QComboBox::currentIndexChanged,this,&AiChatWidget::onSelectionChanged);
    QObject::connect(this->chapterCombo,&QComboBox::currentIndexChanged,this,&AiChatWidget::onSelectionChanged);

    QObject::connect(this, &RAiChatWidget::aiAgentNameChanged, this, [applicationSettings](const QString &name) {
        applicationSettings->setValue(aiChatAgentKey,name);
    });
    QObject::connect(this, &RAiChatWidget::languageNameChanged, this, [applicationSettings](const QString &name) {
        applicationSettings->setValue(aiChatLanguageKey,name);
    });

    // Combo box with agents is updated first by the base class.
    QObject::connect(aiAgentSettingsManager, &RAgentSettingsManager::settingsAdded, this, &AiChatWidget::updateQueryState);
    QObject::connect(aiAgentSettingsManager, &RAgentSettingsManager::settingsRemoved, this, &AiChatWidget::updateQueryState);

    this->updateQueryState();
    this->applyCurrentAgent();
    R_LOG_TRACE_OUT;
}

QString AiChatWidget::getTopicTitle(Topic topic)
{
    switch (topic)
    {
        case Topic::Usage:          return tr("Using Range FEA");
        case Topic::ProblemSetup:   return tr("Problem setup");
        case Topic::Postprocessing: return tr("Postprocessing");
        case Topic::Theory:         return tr("Theory");
        case Topic::General:        return tr("Other");
        default:                    return QString();
    }
}

QString AiChatWidget::getTopicDescription(Topic topic)
{
    switch (topic)
    {
        case Topic::Usage:          return tr("Working with the application: models, geometry, mesh, sessions, solver and reports. Uses the general help, help on actions and tutorials.");
        case Topic::ProblemSetup:   return tr("Problem types, boundary, initial and environment conditions, materials and solver settings. Uses the help on problem setup and tutorials.");
        case Topic::Postprocessing: return tr("Displaying results and creating and editing cuts, isos, stream lines, scalar and vector fields. Uses the help on results and display entities and tutorials.");
        case Topic::Theory:         return tr("Equations and methods behind the solvers. Uses the theory manual, all chapters or the selected one.");
        case Topic::General:        return tr("Other questions about Range FEA and finite element analysis. Uses the general help.");
        default:                    return QString();
    }
}

QString AiChatWidget::buildPrompt(const QString &language) const
{
    R_LOG_TRACE_IN;
    QString documentsText;
    for (const Document &document : this->documents)
    {
        documentsText += "DOCUMENT_BEGIN " + document.path + "\n" + document.content + "\nDOCUMENT_END\n\n";
    }

    QString prompt(systemMessage);
    prompt.replace("<topic_instructions>",AiChatWidget::getTopicInstructions(this->getTopic()));
    prompt.replace("<topic_documents>",documentsText.trimmed());
    prompt += "\n\nRange FEA version: " + RVendor::version().toString();
    prompt += "\n\nCurrent date is: " + QDate::currentDate().toString(Qt::ISODate);
    prompt += "\n\nProduce response in language: " + language;
    R_LOG_TRACE_OUT;
    return prompt;
}

QString AiChatWidget::getSharedDataDescription() const
{
    return tr("your question and the Range FEA help documents of the selected topic. Your models and results are not sent.");
}

QString AiChatWidget::getQueryBlockedReason() const
{
    if (this->aiAgentCombo->count() == 0)
    {
        return tr("Add an AI agent in the AI settings manager first");
    }
    if (this->getTopic() == Topic::None)
    {
        return tr("Select a topic before asking your question");
    }
    if (this->documents.isEmpty())
    {
        return tr("No help documents were found for the selected topic");
    }
    return QString();
}

AiChatWidget::Topic AiChatWidget::getTopic() const
{
    return Topic(this->topicCombo->currentData().toInt());
}

QString AiChatWidget::getTopicInstructions(Topic topic)
{
    switch (topic)
    {
        case Topic::Usage:
            return "Selected topic: using Range FEA.\n"
                   "Help the user to work with the application: sessions, creating, importing and exporting models, drawing and editing geometry, "
                   "surface and volume mesh tools, running the solver, reports and navigation in the 3D area. "
                   "Explain which action to use, where it is found and what its dialog fields mean.";
        case Topic::ProblemSetup:
            return "Selected topic: problem setup.\n"
                   "Help the user to set up a problem: selecting problem types, assigning boundary, initial and environment conditions "
                   "and materials to points, lines, surfaces and volumes, setting their values and units, solver settings, "
                   "monitoring points and the problem task flow. "
                   "Explain the physical meaning of conditions and which entities and problem types they apply to, as the documents describe. "
                   "When a setup is incomplete or contradictory, point it out.";
        case Topic::Postprocessing:
            return "Selected topic: postprocessing.\n"
                   "Help the user to display and evaluate results: selecting result variables and their display, color scales, "
                   "creating and editing cuts, isos, stream lines, scalar fields and vector fields, monitoring point graphs, "
                   "convergence graphs and reports.";
        case Topic::Theory:
            return "Selected topic: theory.\n"
                   "Explain the theory behind the Range FEA solvers: governing equations, assumptions, boundary conditions in mathematical form, "
                   "discretization and solution methods, as described in the theory manual. "
                   "Where the documents allow, relate the theory to conditions and results the user works with in the application.";
        case Topic::General:
            return "Selected topic: other questions.\n"
                   "Answer general questions about Range FEA and finite element analysis. The general help of Range FEA is provided as background.";
        default:
            return "No topic is selected.";
    }
}

QList<QPair<QString,QStringList>> AiChatWidget::getTopicSources(Topic topic)
{
    QList<QPair<QString,QStringList>> sources;
    switch (topic)
    {
        case Topic::Usage:
            sources.append(qMakePair(QString("general"),QStringList{"general_*.md"}));
            sources.append(qMakePair(QString("actions"),QStringList{"action_*.md"}));
            sources.append(qMakePair(QString("tutorials"),QStringList{"tutorial_*.md"}));
            sources.append(qMakePair(QString("3d-area"),QStringList{"*.md"}));
            break;
        case Topic::ProblemSetup:
            sources.append(qMakePair(QString("general"),QStringList{"general_Model.md",
                                       "general_Problem.md",
                                       "general_Problem_type.md",
                                       "general_Boundary_condition.md",
                                       "general_Initial_condition.md",
                                       "general_Environment_condition.md",
                                       "general_Material.md",
                                       "general_Solver.md"}));
            sources.append(qMakePair(QString("actions"),QStringList{"action_problem-*.md",
                                       "action_solver-*.md"}));
            sources.append(qMakePair(QString("tutorials"),QStringList{"tutorial_*.md"}));
            break;
        case Topic::Postprocessing:
            sources.append(qMakePair(QString("general"),QStringList{"general_Model.md",
                                       "general_Results.md"}));
            sources.append(qMakePair(QString("actions"),QStringList{"action_geometry-cut_*.md",
                                       "action_geometry-iso_*.md",
                                       "action_geometry-stream_line_*.md",
                                       "action_geometry-scalar_field_*.md",
                                       "action_geometry-vector_field_*.md",
                                       "action_geometry-entity_merge.md",
                                       "action_geometry-entity_remove.md",
                                       "action_model-reload_results.md",
                                       "action_model-drop_results.md",
                                       "action_problem-define_monitoring_points.md",
                                       "action_report-*.md"}));
            sources.append(qMakePair(QString("3d-area"),QStringList{"*.md"}));
            sources.append(qMakePair(QString("tutorials"),QStringList{"tutorial_*.md"}));
            break;
        case Topic::Theory:
            sources.append(qMakePair(QString("theory"),QStringList{"theory_*.md"}));
            break;
        case Topic::General:
            sources.append(qMakePair(QString("general"),QStringList{"general_*.md"}));
            break;
        default:
            break;
    }
    return sources;
}

QString AiChatWidget::findHelpTopicDir(const QString &helpTopic)
{
    const QDir helpDir(Application::instance()->getApplicationSettings()->getHelpDir());
    const QString languageDir = helpDir.filePath(helpTopic + "/" + Application::instance()->getApplicationSettings()->getLanguageCode());
    if (QDir(languageDir).exists())
    {
        return languageDir;
    }
    return helpDir.filePath(helpTopic + "/en");
}

void AiChatWidget::fillChapters()
{
    R_LOG_TRACE_IN;
    this->chapterCombo->addItem(tr("All chapters"),QString());

    QFile indexFile(QDir(AiChatWidget::findHelpTopicDir("theory")).filePath("index.json"));
    if (!indexFile.open(QIODevice::ReadOnly))
    {
        RLogger::warning("Failed to open theory index file \'%s\'.\n",indexFile.fileName().toUtf8().constData());
        R_LOG_TRACE_OUT;
        return;
    }
    const QJsonArray chapters = QJsonDocument::fromJson(indexFile.readAll()).object().value("chapters").toArray();
    for (const QJsonValue &chapter : chapters)
    {
        const QJsonObject chapterObject = chapter.toObject();
        this->chapterCombo->addItem(chapterObject.value("title").toString(),chapterObject.value("file").toString());
    }
    R_LOG_TRACE_OUT;
}

void AiChatWidget::loadDocuments()
{
    R_LOG_TRACE_IN;
    this->documents.clear();

    const Topic topic = this->getTopic();
    const QString chapterFile = this->chapterCombo->currentData().toString();

    for (const QPair<QString,QStringList> &source : AiChatWidget::getTopicSources(topic))
    {
        QStringList nameFilters = source.second;
        if (topic == Topic::Theory && !chapterFile.isEmpty())
        {
            nameFilters = QStringList{chapterFile};
        }
        const QDir topicDir(AiChatWidget::findHelpTopicDir(source.first));
        const QStringList fileNames = topicDir.entryList(nameFilters,QDir::Files,QDir::Name);
        for (const QString &fileName : fileNames)
        {
            Document document;
            document.path = source.first + "/" + fileName;
            document.content = AiChatWidget::readDocument(topicDir.filePath(fileName));
            if (!document.content.isEmpty())
            {
                this->documents.append(document);
            }
        }
    }

    qsizetype nCharacters = 0;
    for (const Document &document : std::as_const(this->documents))
    {
        nCharacters += document.content.size();
    }

    if (topic == Topic::None)
    {
        this->documentsLabel->clear();
    }
    else
    {
        // Rough estimate of about four characters per token.
        const QLocale locale;
        this->documentsLabel->setText("<small>" + tr("Help documents sent with each question: %1 (about %2 tokens).")
                                      .arg(locale.toString(this->documents.size()),locale.toString(qlonglong(nCharacters / 4)))
                                      + "</small>");
    }
    this->formLayout->setRowVisible(this->documentsLabel,topic != Topic::None);

    RLogger::info("AI chat topic \'%s\' uses %d help documents (%lld characters).\n",
                  AiChatWidget::getTopicTitle(topic).toUtf8().constData(),
                  int(this->documents.size()),
                  qlonglong(nCharacters));
    R_LOG_TRACE_OUT;
}

QString AiChatWidget::readDocument(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        RLogger::warning("Failed to open help document \'%s\'.\n",filePath.toUtf8().constData());
        return QString();
    }
    QString content = QString::fromUtf8(file.readAll());
    // Images can not be read by the agent from here.
    static const QRegularExpression imageExpression("!\\[[^\\]]*\\]\\([^)]*\\)");
    content.remove(imageExpression);
    static const QRegularExpression emptyLinesExpression("\\n{3,}");
    content.replace(emptyLinesExpression,"\n\n");
    return content.trimmed();
}

void AiChatWidget::onSelectionChanged()
{
    R_LOG_TRACE_IN;
    this->formLayout->setRowVisible(this->chapterCombo,this->getTopic() == Topic::Theory);

    this->loadDocuments();

    // Context of the conversation changed, previous answers would not match it.
    this->startNewChat();
    this->updateQueryState();

    const QString prompt = this->buildPrompt(this->languageCombo->currentText());
    RAgent *a = this->agent;
    QMetaObject::invokeMethod(a, [a, prompt]() {
        a->setSystemPrompt(prompt);
    }, Qt::QueuedConnection);
    R_LOG_TRACE_OUT;
}
