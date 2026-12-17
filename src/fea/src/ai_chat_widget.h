#ifndef AI_CHAT_WIDGET_H
#define AI_CHAT_WIDGET_H

#include <QList>
#include <QStringList>

#include <rgl_ai_chat_widget.h>

class QLabel;

class AiChatWidget : public RAiChatWidget
{

    Q_OBJECT

    public:

        //! Topic the questions are about. Each topic defines the help documents sent to the agent.
        enum class Topic
        {
            None = 0,
            Usage,
            ProblemSetup,
            Postprocessing,
            Theory,
            General
        };

    protected:

        //! Help document sent to the agent.
        struct Document
        {
            //! Path relative to the help directory.
            QString path;
            //! Document content.
            QString content;
        };

        //! Selection of topics.
        QComboBox *topicCombo;
        //! Selection of theory chapters.
        QComboBox *chapterCombo;
        //! Information about documents sent with questions.
        QLabel *documentsLabel;
        //! Documents of the selected topic.
        QList<Document> documents;

    public:

        //! Constructor.
        explicit AiChatWidget(RAgentSettingsManager *aiAgentSettingsManager,
                              RApplicationSettings *applicationSettings,
                              QWidget *parent = nullptr);

        //! Return topic title.
        static QString getTopicTitle(Topic topic);

        //! Return topic description.
        static QString getTopicDescription(Topic topic);

    protected:

        //! Build system prompt for the selected topic.
        QString buildPrompt(const QString &language) const override;

        //! Describe the data sent to the AI service.
        QString getSharedDataDescription() const override;

        //! Questions can be asked only after a topic is selected.
        QString getQueryBlockedReason() const override;

        //! Return selected topic.
        Topic getTopic() const;

        //! Return instructions specific to the given topic.
        static QString getTopicInstructions(Topic topic);

        //! Return help documents (topic directory and file name patterns) of the given topic.
        static QList<QPair<QString,QStringList>> getTopicSources(Topic topic);

        //! Return directory holding help documents of given help topic in the application language, falling back to English.
        static QString findHelpTopicDir(const QString &helpTopic);

        //! Fill theory chapter selection from the theory index.
        void fillChapters();

        //! Load documents of the selected topic.
        void loadDocuments();

        //! Read help document and strip parts which carry no information for the agent.
        static QString readDocument(const QString &filePath);

    protected slots:

        //! Topic or chapter selection has changed.
        void onSelectionChanged();

};

#endif // AI_CHAT_WIDGET_H
