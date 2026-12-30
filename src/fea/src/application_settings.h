#ifndef APPLICATION_SETTINGS_H
#define APPLICATION_SETTINGS_H

#include <QString>

#include <rbl_version.h>

#include <rgl_application_settings.h>

#include "render_backend.h"

class ApplicationSettings : public RApplicationSettings
{

    Q_OBJECT

    public:

        //! Format of the model files.
        enum class ModelFormat
        {
            Json = 0, //!< JSON file (*.json or *.json.gz).
            Range     //!< Range model file (*.rbm or *.ram).
        };

        //! Layout of JSON model files.
        enum class ModelJsonLayout
        {
            Compact = 0, //!< Without indentation and line breaks.
            Expanded,    //!< With indentation and line breaks.
            Compressed   //!< Compact and compressed by gzip (*.json.gz).
        };

    protected:

        static const QString sessionFileNameKey;
        static const QString nThreadsKey;
        static const QString nHistoryRecordsKey;
        static const QString processOutputMaxLinesKey;
        static const QString applicationOutputMaxLinesKey;
        static const QString solverPathKey;
        static const QString renderBackendKey;
        static const QString rhiApiKey;
        static const QString problemSelectorTileViewKey;
        static const QString resultsRangeFineAdjustKey;
        static const QString resultsScaleFineAdjustKey;
        static const QString sliverAngleKey;
        static const QString modelFormatKey;
        static const QString modelJsonLayoutKey;
        static const QString modelRangeBinaryKey;

    public:

        //! Constructor.
        explicit ApplicationSettings(QObject *parent = nullptr);

        //! Return users materials directory path.
        QString getMaterialsDir() const;

        //! Return users session directory path.
        QString getSessionDir() const;

        //! Return session file name.
        QString getSessionFileName() const;

        //! Return const reference to Range solver path.
        QString getSolverPath() const;

        //! Set new Range solver path.
        void setSolverPath(const QString &solverPath);

        //! Return number of threads to be used in calculation.
        uint getNThreads() const;

        //! Set number of threads to be used in calculation.
        void setNThreads(uint nThreads);

        //! Return number of history records.
        uint getNHistoryRecords() const;

        //! Set number of history records.
        void setNHistoryRecords(uint nHistoryRecords);

        //! Return maximum number of lines kept in process output.
        uint getProcessOutputMaxLines() const;
        uint getApplicationOutputMaxLines() const;

        //! Set maximum number of lines kept in process output.
        void setProcessOutputMaxLines(uint processOutputMaxLines);
        void setApplicationOutputMaxLines(uint applicationOutputMaxLines);

        //! Return the rendering backend to be used for the 3D view.
        RenderBackend::Type getRenderBackend() const;

        //! Set the rendering backend to be used for the 3D view.
        //! Takes effect the next time the application starts.
        void setRenderBackend(RenderBackend::Type renderBackend);

        //! Return the graphics API the QRhi rendering backend should use.
        RenderBackend::RhiApi getRhiApi() const;

        //! Set the graphics API the QRhi rendering backend should use.
        //! Takes effect the next time the application starts.
        void setRhiApi(RenderBackend::RhiApi rhiApi);

        //! Return true if problem types should be shown as tiles in problem type selector.
        bool getProblemSelectorTileView() const;

        //! Set whether problem types should be shown as tiles in problem type selector.
        void setProblemSelectorTileView(bool tileView);

        //! Return true if fine adjustment of color range is expanded in results.
        bool getResultsRangeFineAdjust() const;

        //! Set whether fine adjustment of color range is expanded in results.
        void setResultsRangeFineAdjust(bool expanded);

        //! Return true if fine adjustment of deformation scale is expanded in results.
        bool getResultsScaleFineAdjust() const;

        //! Set whether fine adjustment of deformation scale is expanded in results.
        void setResultsScaleFineAdjust(bool expanded);

        //! Return angle [deg] - elements with smallest angle below it are highlighted as slivers.
        double getSliverAngle() const;

        //! Set angle [deg] below which elements are highlighted as slivers.
        void setSliverAngle(double sliverAngle);

        //! Return file format in which new models are saved.
        ModelFormat getModelFormat() const;

        //! Set file format in which new models are saved.
        void setModelFormat(ModelFormat modelFormat);

        //! Return layout of JSON model files.
        ModelJsonLayout getModelJsonLayout() const;

        //! Set layout of JSON model files.
        void setModelJsonLayout(ModelJsonLayout modelJsonLayout);

        //! Return true if new Range model files are binary and false if they are ASCII.
        bool getModelRangeBinary() const;

        //! Set whether new Range model files are binary or ASCII.
        void setModelRangeBinary(bool binary);

        //! Return file extension with which new models are saved.
        QString getModelFileExtension() const;

        //! Return maximum number of Threads.
        static uint getMaxThreads();

        //! Return default range solver executable.
        static QString getDefaultSolverPath();

        //! Return default number of threads.
        static uint getDefaultNThreads();

        //! Return default number of history records.
        static uint getDefaultNHistoryRecords();

        //! Return default maximum number of lines kept in process output.
        static uint getDefaultProcessOutputMaxLines();
        static uint getDefaultApplicationOutputMaxLines();

        //! Return default rendering backend.
        static RenderBackend::Type getDefaultRenderBackend();

        //! Return default graphics API for the QRhi rendering backend.
        static RenderBackend::RhiApi getDefaultRhiApi();

        //! Return default angle [deg] below which elements are highlighted as slivers.
        static double getDefaultSliverAngle();

        //! Return default file format in which new models are saved.
        static ModelFormat getDefaultModelFormat();

        //! Return default layout of JSON model files.
        static ModelJsonLayout getDefaultModelJsonLayout();

        //! Return whether new Range model files are by default binary.
        static bool getDefaultModelRangeBinary();

    signals:

        //! Number of history records has changed.
        void nHistoryRecordsChanged(uint nHistoryRecords);

        //! Rendering backend has changed.
        void renderBackendChanged(RenderBackend::Type renderBackend);

        //! Graphics API of the QRhi rendering backend has changed.
        void rhiApiChanged(RenderBackend::RhiApi rhiApi);

        //! Angle [deg] below which elements are highlighted as slivers has changed.
        void sliverAngleChanged(double sliverAngle);

};

#endif /* APPLICATION_SETTINGS_H */
