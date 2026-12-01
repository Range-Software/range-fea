#include <algorithm>
#include <cmath>

#include <QFileDialog>
#include <QHash>
#include <QLocale>
#include <QMatrix4x4>
#include <QPainter>
#include <QPainterPath>
#include <QGuiApplication>
//#include <QDesktopWidget>

#include <rbl_stop_watch.h>
#include <rgl_icon.h>

#include "color_scale.h"
#include "gl_widget.h"
#include "screenshot_options_dialog.h"
#include "gl_arrow.h"
#include "gl_axis.h"
#include "gl_boundary_conditions.h"
#include "gl_dimension.h"
#include "gl_cut_plane.h"
#include "gl_grid.h"
#include "gl_line.h"
#include "gl_point.h"
#include "gl_rotation_sphere.h"
#include "gl_functions.h"
#include "gl_state_cache.h"
#include "gl_render_surface.h"
#include "rhi_render_surface.h"
#include "render_backend.h"
#include "render_matrix_stack.h"
#include "render_overlay_widget.h"
#include "rhi_renderer.h"
#include "pick_list.h"
#include "application.h"
#include "application_settings.h"
#include "main_window.h"
#include "session.h"
#include "draw_engine.h"

#ifndef GL_MULTISAMPLE
#define GL_MULTISAMPLE  0x809D
#endif

const GLsizei GLWidget::lAxisWpWidth = 100;
const GLsizei GLWidget::lAxisWpHeight = 100;

// ---------------------------------------------------------------------------
// Matrix conversion helpers (file-scope, not exposed in the header).
// OpenGL matrices are stored column-major: element at (row r, col c) is at
// index c*4+r.  QMatrix4x4::constData() returns the same column-major layout.
// ---------------------------------------------------------------------------

// Build a QMatrix4x4 from a column-major GL double[16] array.
static QMatrix4x4 matrixFromGL(const double m[16])
{
    // QMatrix4x4(m11,m12,...) constructor takes values in ROW-major order.
    return QMatrix4x4(float(m[0]), float(m[4]), float(m[8]),  float(m[12]),
                      float(m[1]), float(m[5]), float(m[9]),  float(m[13]),
                      float(m[2]), float(m[6]), float(m[10]), float(m[14]),
                      float(m[3]), float(m[7]), float(m[11]), float(m[15]));
}

// Write a QMatrix4x4 into a column-major GL double[16] array.
static void matrixToGL(const QMatrix4x4 &m, double out[16])
{
    // constData() returns data in column-major order — direct assignment.
    const float *d = m.constData();
    for (int i = 0; i < 16; i++)
    {
        out[i] = double(d[i]);
    }
}

GLWidget::GLWidget(uint modelID, QWidget *parent)
    : QWidget(parent),
      modelID(modelID),
      drx(0.0),
      dry(0.0),
      dtx(0.0),
      dty(0.0),
      dtz(0.0),
      dscale(0.0),
      mscale(1.0),
      scale(1.0),
      drawStreamLinePosition(false),
      drawScaleOrigin(false),
      drawRotationOrigin(false),
      drawLocalDirections(false),
      drawCutPlane(false),
      drawMoveNodes(false),
      useGlVoidModelList(false),
      clippingPlaneEnabled(false),
      clippingPlaneDistance(0.5),
      showRotationSphere(false),
      twoSidedFace(false),
      highlightSelected(true),
      lightsNeedUpdate(true),
      cachedNLights(0),
      currentGLColor(Qt::white),
      renderSurface(nullptr),
      overlayWidget(nullptr),
      clearColor(Qt::black),
      screenShotHideGlobalAxis(false),
      screenShotHideModelDimensions(false)
{
    // Initialise projMatrix to identity (column-major).
    for (int i = 0; i < 16; i++) this->projMatrix[i] = (i % 5 == 0) ? 1.0 : 0.0;
    R_LOG_TRACE_IN;
    this->desktopDevicePixelRatio = Application::instance()->getMainWindow()->devicePixelRatio();

    this->setFocusPolicy(Qt::StrongFocus);
    this->setAutoFillBackground(false);

    // Create the backend specific render surface and stack the 2D overlay on top.
    if (RenderBackend::isRhi())
    {
        this->renderSurface = new RhiRenderSurface(this, this);
    }
    else
    {
        this->renderSurface = new GLRenderSurface(this, this);
    }
    this->renderSurface->asWidget()->setGeometry(this->rect());

    this->overlayWidget = new RenderOverlayWidget(this, this);
    this->overlayWidget->setGeometry(this->rect());
    this->overlayWidget->raise();

    QString displayPropertiesFileName(Application::instance()->getSession()->getModel(this->modelID).buildDataFileName(RGLDisplayProperties::getDefaultFileExtension(true)));

    this->displayProperties.load(displayPropertiesFileName);

    QObject::connect(Application::instance()->getSession(),&Session::entityVisibilityChanged,this,&GLWidget::onEntityVisibilityChanged);
    QObject::connect(Application::instance()->getSession(),&Session::displayPropertiesChanged,this,&GLWidget::onDisplayPropertiesChanged);
    this->connect(Application::instance()->getSession(),
                  SIGNAL(variableDataChanged(uint,RVariableType)),
                  SLOT(onVariableDataChanged(uint,RVariableType)));
    this->connect(Application::instance()->getSession(),
                  SIGNAL(variableDataChanged(SessionEntityID,RVariableType)),
                  SLOT(onVariableDataChanged(SessionEntityID,RVariableType)));
    QObject::connect(Application::instance()->getSession(),&Session::modelChanged,this,&GLWidget::onModelChanged);
    QObject::connect(Application::instance()->getSession(),&Session::modelSelectionChanged,this,&GLWidget::onModelSelectionChanged);
    QObject::connect(Application::instance()->getSession(),&Session::resultsChanged,this,&GLWidget::onResultsChanged);
    QObject::connect(Application::instance()->getSession(),&Session::problemChanged,this,&GLWidget::onProblemChanged);
    QObject::connect(Application::instance()->getSession(),&Session::beginDrawStreamLinePosition,this,&GLWidget::onBeginDrawStreamLinePosition);
    QObject::connect(Application::instance()->getSession(),&Session::endDrawStreamLinePosition,this,&GLWidget::onEndDrawStreamLinePosition);
    QObject::connect(Application::instance()->getSession(),&Session::beginDrawScaleOrigin,this,&GLWidget::onBeginDrawScaleOrigin);
    QObject::connect(Application::instance()->getSession(),&Session::endDrawScaleOrigin,this,&GLWidget::onEndDrawScaleOrigin);
    QObject::connect(Application::instance()->getSession(),&Session::beginDrawRotationOrigin,this,&GLWidget::onBeginDrawRotationOrigin);
    QObject::connect(Application::instance()->getSession(),&Session::endDrawRotationOrigin,this,&GLWidget::onEndDrawRotationOrigin);
    QObject::connect(Application::instance()->getSession(),&Session::beginDrawLocalDirections,this,&GLWidget::onBeginDrawLocalDirections);
    QObject::connect(Application::instance()->getSession(),&Session::endDrawLocalDirections,this,&GLWidget::onEndDrawLocalDirections);
    QObject::connect(Application::instance()->getSession(),&Session::beginDrawCutPlane,this,&GLWidget::onBeginDrawCutPlane);
    QObject::connect(Application::instance()->getSession(),&Session::endDrawCutPlane,this,&GLWidget::onEndDrawCutPlane);
    QObject::connect(Application::instance()->getSession(),&Session::beginDrawMoveNodes,this,&GLWidget::onBeginDrawMoveNodes);
    QObject::connect(Application::instance()->getSession(),&Session::endDrawMoveNodes,this,&GLWidget::onEndDrawMoveNodes);
    QObject::connect(Application::instance()->getSession()->getDrawEngine(),&DrawEngine::objectAdded,this,&GLWidget::onDrawObjectAdded);
    QObject::connect(Application::instance()->getSession()->getDrawEngine(),&DrawEngine::objectRemoved,this,&GLWidget::onDrawObjectRemoved);
    QObject::connect(Application::instance()->getSession()->getDrawEngine(),&DrawEngine::objectChanged,this,&GLWidget::onDrawObjectChanged);
    R_LOG_TRACE_OUT;
}

uint GLWidget::getModelID() const
{
    R_LOG_TRACE;
    return this->modelID;
}

void GLWidget::setModelID(uint modelID)
{
    R_LOG_TRACE_IN;
    this->modelID = modelID;
    R_LOG_TRACE_OUT;
}

QSize GLWidget::minimumSizeHint() const
{
    R_LOG_TRACE;
    return QSize(50, 50);
}

QSize GLWidget::sizeHint() const
{
    R_LOG_TRACE;
    return QSize(400, 400);
}

void GLWidget::initializeRender()
{
    R_LOG_TRACE_IN;
    this->resetView(-45.0, 0.0, -135.0);

    RenderMatrixStack::reset();

    if (RenderBackend::isRhi())
    {
        // Shaders of the QRhi backend are baked at build time and loaded by RhiRenderer.
        R_LOG_TRACE_OUT;
        return;
    }

    RLogger::info("GL_VERSION  : %s\n", glGetString(GL_VERSION));
    RLogger::info("GL_RENDERER : %s\n", glGetString(GL_RENDERER));
    RLogger::info("GL_SHADING_LANGUAGE_VERSION: %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

    // Load GLSL shader programs from Qt resources (require an active GL context).
    static const char *kMainVertPath = ":/shaders/main.vert";
    static const char *kMainFragPath = ":/shaders/main.frag";
    static const char *kFlatVertPath = ":/shaders/flat.vert";
    static const char *kFlatFragPath = ":/shaders/flat.frag";

    if (!this->mainShaderProgram.load(kMainVertPath, kMainFragPath))
    {
        RLogger::warning("GLWidget: failed to load main shader program ('%s' + '%s')\n",
                         kMainVertPath, kMainFragPath);
    }
    else
    {
        RLogger::info("GLWidget: main shader loaded OK\n");
    }
    if (!this->flatShaderProgram.load(kFlatVertPath, kFlatFragPath))
    {
        RLogger::warning("GLWidget: failed to load flat shader program ('%s' + '%s')\n",
                         kFlatVertPath, kFlatFragPath);
    }
    else
    {
        RLogger::info("GLWidget: flat shader loaded OK\n");
    }

    R_LOG_TRACE_OUT;
}

void GLWidget::resizeRender(int width, int height)
{
    R_LOG_TRACE_IN;
    if (width <= 0 || height <= 0)
    {
        R_LOG_TRACE_OUT;
        return;
    }

    RenderMatrixStack::setViewport(0, 0,
                                   int(width*this->desktopDevicePixelRatio),
                                   int(height*this->desktopDevicePixelRatio));

    GLdouble winRatio = GLdouble(height)/GLdouble(width);
    GLdouble winScale = this->calculateViewDepth();

    RenderMatrixStack::setOrtho(-1.0, 1.0, -winRatio, winRatio, -winScale, winScale);
    R_LOG_TRACE_OUT;
}

void GLWidget::paintRender()
{
    R_LOG_TRACE_IN;
    // A screenshot may ask for a solid background of its own.
    const bool useScreenShotBg = this->screenShotBgColor.isValid();
    this->qglClearColor(useScreenShotBg ? this->screenShotBgColor : this->displayProperties.getBgColor());

    // Text labels are collected during the traversal below and drawn afterwards
    // by the 2D overlay, so the list from the previous frame is dropped here.
    this->glTextRenderer.clear();

    RenderMatrixStack::pushMatrix();

    if (RenderBackend::isOpenGL())
    {
        // The QRhi backend clears at the start of its single render pass.
        GL_SAFE_CALL(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
        GL_SAFE_CALL(glShadeModel(GL_SMOOTH));
        GL_SAFE_CALL(glEnable(GL_MULTISAMPLE));
        GL_SAFE_CALL(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
    }

    // Initialize state cache once per frame (write-through, no GPU query)
    GLStateCache::instance().initialize();
    GLStateCache::instance().setDepthTest(GL_TRUE);
    GLStateCache::instance().setDepthFunc(GL_LEQUAL);
    GLStateCache::instance().setBlend(GL_TRUE);
    GLStateCache::instance().setClipPlane(false);

    if (this->displayProperties.getBgGradient() && !useScreenShotBg)
    {
        this->drawBackgroundGradient();
    }

    this->drawModel();

    RenderMatrixStack::popMatrix();

    // Leave the GPU in the state the next frame's initialize() assumes.
    GLStateCache::instance().restoreDefaults();

    if (RenderBackend::isOpenGL())
    {
        GL_SAFE_CALL(glFlush());
    }

    // The overlay repaints with the labels this frame produced.
    if (this->overlayWidget)
    {
        this->overlayWidget->update();
    }
    R_LOG_TRACE_OUT;
}

void GLWidget::paintOverlay(QPainter &painter)
{
    this->paintOverlay(painter,ScreenShotOptions());
}

void GLWidget::paintOverlay(QPainter &painter, const ScreenShotOptions &options)
{
    R_LOG_TRACE_IN;
    this->glTextRenderer.render(painter);

    painter.setFont(QGuiApplication::font());

    if (!options.removeValueRanges)
    {
        this->drawValueRanges(painter);
    }
    if (!options.removeInfoBoxes)
    {
        this->drawMessageBox(painter);
        this->drawInfoBox(painter);
    }
    if (!options.removeLocalAxis)
    {
        this->drawLocalAxis(painter);
    }
    R_LOG_TRACE_OUT;
}

void GLWidget::update()
{
    QWidget::update();
    if (this->renderSurface)
    {
        this->renderSurface->requestUpdate();
    }
    if (this->overlayWidget)
    {
        this->overlayWidget->update();
    }
}

const QColor &GLWidget::getClearColor() const
{
    return this->clearColor;
}

double GLWidget::findModelLength(double viewLength) const
{
    double viewScale = double(this->mscale) * double(this->scale);
    if (viewScale < RConstants::eps)
    {
        return viewLength;
    }
    return viewLength / viewScale;
}

void GLWidget::releaseRenderResources()
{
    R_LOG_TRACE_IN;
    this->glModelList.clear();
    this->glVoidModelList.clear();
    R_LOG_TRACE_OUT;
}

void GLWidget::resizeEvent(QResizeEvent *resizeEvent)
{
    QWidget::resizeEvent(resizeEvent);
    if (this->renderSurface)
    {
        this->renderSurface->asWidget()->setGeometry(this->rect());
    }
    if (this->overlayWidget)
    {
        this->overlayWidget->setGeometry(this->rect());
        this->overlayWidget->raise();
    }
}

void GLWidget::drawBackgroundGradient()
{
    R_LOG_TRACE_IN;

    // MAIN VIEWPORT
    RenderMatrixStack::setViewport(0, 0,
                                   int(this->width()*this->desktopDevicePixelRatio),
                                   int(this->height()*this->desktopDevicePixelRatio));

    RenderMatrixStack::setOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    RenderMatrixStack::loadIdentity();

    // The gradient is a full-screen backdrop: it neither tests nor writes depth,
    // which replaces the depth buffer clear the OpenGL backend used to do here
    // (QRhi can only clear at the start of a render pass).
    GLStateCache &stateCache = GLStateCache::instance();
    stateCache.setDepthTest(GL_FALSE);
    stateCache.setDepthMask(GL_FALSE);
    stateCache.disableLighting();
    stateCache.disableTexture1D();
    stateCache.setLineSmooth(GL_TRUE);
    if (RenderBackend::isOpenGL())
    {
        // Disable directly as well: if the cache and the GPU ever disagree, a lit
        // or textured backdrop turns the white overlay gray.
        GL_SAFE_CALL(glDisable(GL_LIGHTING));
        GL_SAFE_CALL(glDisable(GL_TEXTURE_1D));
    }

    GLFunctions::begin(GL_TRIANGLE_FAN);

    this->qglColor(QColor(255,255,255,0));
    GLFunctions::vertex3d( 1.0,  0.3, 0.0);
    GLFunctions::vertex3d(-1.0,  0.3, 0.0);
    this->qglColor(QColor(255,255,255,100));
    GLFunctions::vertex3d(-1.0, -1.0, 0.0);
    GLFunctions::vertex3d( 1.0, -1.0, 0.0);

    GLFunctions::end();

    stateCache.setDepthMask(GL_TRUE);
    stateCache.setDepthTest(GL_TRUE);
    R_LOG_TRACE_OUT;
}

void GLWidget::drawModel()
{
    R_LOG_TRACE_IN;
    // MAIN VIEWPORT
    RenderMatrixStack::setViewport(0, 0,
                                   int(this->width()*this->desktopDevicePixelRatio),
                                   int(this->height()*this->desktopDevicePixelRatio));

    GLdouble winRatio = GLdouble(this->height())/GLdouble(this->width());
    GLdouble winScale = this->calculateViewDepth();

    RenderMatrixStack::setOrtho(-1.0, 1.0, -winRatio, winRatio, -winScale, winScale);
    RenderMatrixStack::getProjectionGL(this->projMatrix);

    RenderMatrixStack::loadIdentity();

    GLStateCache &stateCache = GLStateCache::instance();
    stateCache.enableLighting();

    // Only update lights when they change (cached lighting setup)
    if (this->lightsNeedUpdate || this->cachedNLights != this->displayProperties.getNLights())
    {
        RLogger::trace("Updating lights\n");
        if (RenderBackend::isOpenGL())
        {
            // Disable all lights first if count changed
            if (this->cachedNLights != this->displayProperties.getNLights())
            {
                for (uint i=0;i<8;i++)
                {
                    GL_SAFE_CALL(glDisable(GL_LIGHT0 + i));
                }
            }
            for (uint i=0;i<this->displayProperties.getNLights();i++)
            {
                this->showLight(this->displayProperties.getLight(i));
            }
            GL_SAFE_CALL(glLightModelf(GL_LIGHT_MODEL_TWO_SIDE, 1.0));
            GL_SAFE_CALL(glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE));
            GL_SAFE_CALL(glEnable(GL_COLOR_MATERIAL));
            GL_SAFE_CALL(glMaterialf(GL_FRONT, GL_SHININESS, 1.0));
        }
        this->cachedNLights = this->displayProperties.getNLights();
        this->lightsNeedUpdate = false;
    }

    RLogger::trace("Apply transformations\n");
    // applyTransformations() updates this->gMatrix CPU-side (no GL readback).
    this->applyTransformations();
    if (this->clippingPlaneEnabled)
    {
        // Set the clip plane while the model-view is identity so the plane
        // equation is specified directly in eye space.
        const double clippingPlane[4] = {
            0.0, 0.0, -1.0,
            -double(this->scale) + 2.0 * this->clippingPlaneDistance * double(this->scale)
        };
        stateCache.setClipPlane(false, clippingPlane);
    }
    RenderMatrixStack::loadMatrix(this->gMatrix);

    if (this->displayProperties.getDrawGlobalAxis() && !this->screenShotHideGlobalAxis)
    {
        RLogger::trace("Draw main axis\n");
        // Draw main axis
        GLAxis gAxis(this,GL_AXIS_GLOBAL);
        gAxis.setSize(0.8f/this->scale);
        gAxis.paint();
    }

    if (this->showRotationSphere)
    {
        RLogger::trace("Draw rotation sphere\n");
        // Draw rotation sphere
        int lineColorValue = qGray(this->getGLDisplayProperties().getBgColor().rgb()) < 96 ? 255 : 0;
        this->qglColor(QColor(lineColorValue,lineColorValue,lineColorValue,255));

        RR3Vector p,d;
        this->calculatePickRay(QPoint(int(ceil(double(this->width())/2.0)),int(ceil(double(this->height())/2.0))),0.0,p,d,false);

        GLRotationSphere gRotationSphere(this,RR3Vector(p[0],p[1],p[2]),(0.5/double(this->scale)));
        gRotationSphere.paint();
    }

    stateCache.setDepthTest(GL_TRUE);
    stateCache.setNormalize(GL_TRUE);
    stateCache.setLineSmooth(GL_TRUE);
    if (RenderBackend::isOpenGL())
    {
        GL_SAFE_CALL(glEnable(GL_POINT_SMOOTH));
        GL_SAFE_CALL(glDisable(GL_POLYGON_SMOOTH));
    }

    // Set default point/line sizes for entity rendering (avoids per-entity state queries)
    stateCache.setPointSize(10.0f);
    stateCache.setLineWidth(1.0f);

    // Apply model scale
    RenderMatrixStack::scale(double(this->mscale),double(this->mscale),double(this->mscale));

    if (this->clippingPlaneEnabled)
    {
        stateCache.setClipPlane(true);
    }

    // Upload the light set the QRhi shaders read from their uniform block.
    if (RenderBackend::isRhi())
    {
        std::vector<QVector4D> positions;
        std::vector<QVector4D> ambients;
        std::vector<QVector4D> diffuses;
        this->collectLights(positions, ambients, diffuses);
        if (RhiRenderer *renderer = RhiRenderer::current())
        {
            renderer->setLights(positions, ambients, diffuses);
        }
        stateCache.setTwoSided(false);
        stateCache.setHighlight(false);
    }

    // Bind the GLSL shader for model rendering and upload frame uniforms.
    // Full modelview = accumulated rotation/translation matrix × model scale.
    if (RenderBackend::isOpenGL() && this->mainShaderProgram.isValid())
    {
        std::vector<QVector4D> positions;
        std::vector<QVector4D> ambients;
        std::vector<QVector4D> diffuses;
        this->collectLights(positions, ambients, diffuses);

        this->mainShaderProgram.bind();
        stateCache.setShaderProgram(&this->mainShaderProgram);

        this->mainShaderProgram.setUniformMatrix4x4("uProjection", RenderMatrixStack::getProjection());
        this->mainShaderProgram.setUniformMatrix4x4("uModelView", RenderMatrixStack::getModelView());

        for (size_t i = 0; i < positions.size(); i++)
        {
            char buf[64];

            snprintf(buf, sizeof(buf), "uLights[%u].position", uint(i));
            this->mainShaderProgram.setUniformVector3D(buf, positions[i].toVector3D());

            snprintf(buf, sizeof(buf), "uLights[%u].ambient", uint(i));
            this->mainShaderProgram.setUniformVector4D(buf, ambients[i]);

            snprintf(buf, sizeof(buf), "uLights[%u].diffuse", uint(i));
            this->mainShaderProgram.setUniformVector4D(buf, diffuses[i]);
        }
        this->mainShaderProgram.setUniformInt("uNumLights", int(positions.size()));

        this->mainShaderProgram.setUniformBool("uUseLighting", true);
        this->mainShaderProgram.setUniformBool("uUseTexture", false);
        this->mainShaderProgram.setUniformBool("uTwoSided", false);
        this->mainShaderProgram.setUniformBool("uHighlight", false);
        this->mainShaderProgram.setUniformInt("uBandCount", 0);
        this->mainShaderProgram.setUniformBool("uBandOutline", false);
        this->mainShaderProgram.setUniformInt("uColorMap", 0);
    }

    if (Application::instance()->getSession()->getModel(this->getModelID()).glDrawTrylock())
    {
        RLogger::trace("Draw model\n");

        RStopWatch modelDrawStopWatch;
        modelDrawStopWatch.reset();

        // Draw model
        Application::instance()->getSession()->getModel(this->getModelID()).glDraw(this);
        // Draw picked elements
        Application::instance()->getSession()->getModel(this->getModelID()).glDraw(this,Application::instance()->getSession()->getPickList().getItems(this->getModelID()));
        // Unlock drawing lock
        Application::instance()->getSession()->getModel(this->getModelID()).glDrawUnlock();

        this->modelDrawTime = modelDrawStopWatch.getMiliSeconds();
    }

    if (this->clippingPlaneEnabled)
    {
        stateCache.setClipPlane(false);
    }

    // Draw draw-engine objects (shader must still be bound for VBO normal/lighting to work)
    RLogger::trace("Draw engine objects\n");
    const DrawEngine *pDrawEngine = Application::instance()->getSession()->getDrawEngine();
    for (uint i=0;i<pDrawEngine->getNObjects();i++)
    {
        pDrawEngine->getObject(i)->glDraw(this);
    }

    // Release shader — draw-engine objects above need it, everything below uses fixed-function.
    if (RenderBackend::isOpenGL() && this->mainShaderProgram.isValid())
    {
        this->mainShaderProgram.release();
        stateCache.setShaderProgram(nullptr);
    }

    // Draw local directions
    if (this->drawLocalDirections)
    {
        RLogger::trace("Draw local directions\n");

        int lineColorValue = qGray(this->getGLDisplayProperties().getBgColor().rgb()) < 96 ? 255 : 0;
        this->qglColor(QColor(lineColorValue,lineColorValue,lineColorValue,255));

        // Positions are in model units (model scale is applied), so the arrow length is a fraction of the model size
        // divided by zoom - constant on screen. Head is sized like the model dimension arrow heads.
        double arrowLength = 2.0*GLDimension::arrowScale/double(this->mscale*this->scale);

        foreach (const RLocalDirection &localDirection, this->localDirections)
        {
            RR3Vector direction(localDirection.getDirection());
            direction.normalize();
            direction *= arrowLength;
            GLArrow localRotationArrow(this,localDirection.getPosition(),direction,true,false,0.25);
            localRotationArrow.paint();
        }
    }

    // Draw model dimensions
    if (this->displayProperties.getShowModelDimensions() && !this->screenShotHideModelDimensions)
    {
        RLogger::trace("Draw model dimensions\n");

        double xMin=0.0,xMax=0.0,yMin=0.0,yMax=0.0,zMin=0.0,zMax=0.0;
        Application::instance()->getSession()->getModel(this->getModelID()).findNodeLimits(xMin,xMax,yMin,yMax,zMin,zMax);
        int lineColorValue = qGray(this->getGLDisplayProperties().getBgColor().rgb()) < 96 ? 255 : 0;
        this->qglColor(QColor(lineColorValue,lineColorValue,lineColorValue,100));

        GLDimension gDimension(this,1.0/double(this->scale),xMin,xMax,yMin,yMax,zMin,zMax);
        gDimension.paint();
    }

    // Draw grid
    if (this->displayProperties.getShowModelGrid())
    {
        RLogger::trace("Draw main grid\n");

        RLimitBox modelLimitBox = Application::instance()->getSession()->getModel(this->getModelID()).findNodeLimits();
        RLimitBox drawLimitBox;

        if (Application::instance()->getSession()->getDrawEngine()->findLimits(drawLimitBox))
        {
            modelLimitBox.merge(drawLimitBox);
        }

        int lineColorValue = qGray(this->getGLDisplayProperties().getBgColor().rgb()) < 96 ? 255 : 0;
        this->qglColor(QColor(lineColorValue,lineColorValue,lineColorValue,100));

        GLGrid gGrid(this,1.0/double(this->scale),modelLimitBox);
        gGrid.paint();
    }

    // Draw nodes to move
    if (this->drawMoveNodes)
    {
        RLogger::trace("Draw nodes to move\n");
        for (QMap<SessionNodeID,RR3Vector>::const_iterator it = this->nodesToMove.constBegin();
             it != this->nodesToMove.constEnd();
             ++it)
        {
            if (this->getModelID() != it.key().getMid())
            {
                continue;
            }
            this->qglColor(Qt::red);
            GLLine gLine(this,Application::instance()->getSession()->getModel(this->getModelID()).getNode(it.key().getNid()).toVector(),it.value(),3.0);
            gLine.paint();
            GLPoint gPoint(this,it.value(),8.0);
            gPoint.paint();
        }
    }

    // Draw stream line position
    if (this->drawStreamLinePosition && this->streamLinePosition != RR3Vector(0.0,0.0,0.0))
    {
        RLogger::trace("Draw stream line position\n");
        RenderMatrixStack::pushMatrix();

        RenderMatrixStack::translate(this->streamLinePosition[0],this->streamLinePosition[1],this->streamLinePosition[2]);

        GLAxis gAxis(this,GL_AXIS_POSITION,tr("Stream line"));
        gAxis.setSize(0.8f);
        gAxis.paint();

        RenderMatrixStack::popMatrix();
    }

    // Draw geometry scale origin
    if (this->drawScaleOrigin && this->scaleOrigin != RR3Vector(0.0,0.0,0.0))
    {
        RLogger::trace("Draw geometry scale origin\n");
        RenderMatrixStack::pushMatrix();

        RenderMatrixStack::translate(this->scaleOrigin[0],this->scaleOrigin[1],this->scaleOrigin[2]);

        GLAxis gAxis(this,GL_AXIS_POSITION,tr("Scale"));
        gAxis.setSize(0.8f);
        gAxis.paint();

        RenderMatrixStack::popMatrix();
    }

    // Draw geometry rotation origin
    if (this->drawRotationOrigin && this->rotationOrigin != RR3Vector(0.0,0.0,0.0))
    {
        RLogger::trace("Draw geometry rotation origin\n");
        RenderMatrixStack::pushMatrix();

        RenderMatrixStack::translate(this->rotationOrigin[0],this->rotationOrigin[1],this->rotationOrigin[2]);

        GLAxis gAxis(this,GL_AXIS_POSITION,tr("Rotation"));
        gAxis.setSize(0.8f);
        gAxis.paint();

        RenderMatrixStack::popMatrix();
    }

    // Draw cut plane.
    if (this->drawCutPlane)
    {
        RLogger::trace("Draw cut plane\n");
        GLCutPlane glCutPlane(this,this->cutPlane);
        glCutPlane.setSize(1.2f/this->mscale);
        glCutPlane.paint();
    }

    // Restore original scale.
    RLogger::trace("Restore scale\n");
    double invMscale = 1.0/double(this->mscale);
    RenderMatrixStack::scale(invMscale,invMscale,invMscale);

    // Update lMatrix CPU-side (same rotation increments, no translation).
    {
        QMatrix4x4 lDelta;
        if (this->drx != 0.0f)
            lDelta.rotate(this->drx, 1.0f, 0.0f, 0.0f);
        if (this->dry != 0.0f)
            lDelta.rotate(this->dry, 0.0f, 1.0f, 0.0f);
        QMatrix4x4 lNew = lDelta * matrixFromGL(this->lMatrix);
        matrixToGL(lNew, this->lMatrix);
    }

    this->dtx = this->dty = this->dtz = 0.0;
    this->drx = this->dry = 0.0;
    this->dscale = 0.0;
    R_LOG_TRACE_OUT;
} // drawModel()

// Value range legend displays values and units using common scale.
struct ValueRangeScale
{
    double factor;
    QString units;
};

static QString formatValueRangeUnits(const QString &units)
{
    if (units == "N/A")
    {
        return QString();
    }
    QString displayUnits(units);
    displayUnits.replace("^2",QStringLiteral("²"));
    displayUnits.replace("^3",QStringLiteral("³"));
    displayUnits.replace("*",QStringLiteral("·"));
    return displayUnits;
}

static QString formatValueRangeExponent(int exponent)
{
    const QString superscriptDigits = QStringLiteral("⁰¹²³⁴⁵⁶⁷⁸⁹");
    QString superscript = (exponent < 0) ? QStringLiteral("⁻") : QString();
    const QString digits = QString::number(std::abs(exponent));
    for (const QChar &digit : digits)
    {
        superscript += superscriptDigits.at(digit.digitValue());
    }
    return QStringLiteral("×") + "10" + superscript;
}

static ValueRangeScale findValueRangeScale(double maxAbsValue, const QString &units)
{
    const QString displayUnits = formatValueRangeUnits(units);
    ValueRangeScale scale = { 1.0, displayUnits };

    if (!std::isfinite(maxAbsValue) || maxAbsValue <= 0.0)
    {
        return scale;
    }

    int exponent = int(std::floor(std::log10(maxAbsValue)/3.0))*3;

    // Only simple units can take SI prefix. Seconds are not scaled to kiloseconds.
    const bool canUsePrefix = QStringList({"Pa","N","W","V","Hz","T","m","s"}).contains(units);
    if (canUsePrefix && exponent >= -9 && exponent <= (units == "s" ? 0 : 12))
    {
        const QStringList prefixes = { "n", QStringLiteral("µ"), "m", "", "k", "M", "G", "T" };
        scale.factor = std::pow(10.0,exponent);
        scale.units = prefixes.at((exponent+9)/3) + displayUnits;
    }
    else if (canUsePrefix || maxAbsValue >= 1.0e4 || maxAbsValue < 1.0e-2)
    {
        scale.factor = std::pow(10.0,exponent);
        scale.units = formatValueRangeExponent(exponent);
        if (!displayUnits.isEmpty())
        {
            scale.units += " " + displayUnits;
        }
    }
    return scale;
}

// Number of decimals needed to show value with four significant digits and to distinguish lower from upper value.
static int findValueRangeDecimals(double lowerValue, double upperValue)
{
    const double maxAbsValue = std::max(std::abs(lowerValue),std::abs(upperValue));
    const double range = std::abs(upperValue - lowerValue);

    int decimals = 0;
    if (std::isfinite(maxAbsValue) && maxAbsValue > 0.0)
    {
        decimals = 3 - int(std::floor(std::log10(maxAbsValue)));
    }
    if (std::isfinite(range) && range > 0.0)
    {
        decimals = std::max(decimals,1 - int(std::floor(std::log10(range))));
    }
    return std::clamp(decimals,0,6);
}

static QString formatValueRangeNumber(double value, int decimals)
{
    const QLocale locale;
    QString text = locale.toString(value,'f',decimals);
    if (decimals > 0)
    {
        while (text.endsWith(locale.zeroDigit()))
        {
            text.chop(locale.zeroDigit().size());
        }
        if (text.endsWith(locale.decimalPoint()))
        {
            text.chop(locale.decimalPoint().size());
        }
    }
    return (text == locale.negativeSign() + locale.zeroDigit()) ? locale.zeroDigit() : text;
}

static QString formatValueRangeQuantity(double value, const QString &units)
{
    const ValueRangeScale scale = findValueRangeScale(std::abs(value),units);
    const double scaledValue = value/scale.factor;
    return formatValueRangeNumber(scaledValue,findValueRangeDecimals(scaledValue,scaledValue)) + " " + scale.units;
}

// Round step between ticks: 1, 2 or 5 times power of ten.
static double findValueRangeTickStep(double range, int nIntervals)
{
    const double rawStep = range/double(nIntervals);
    if (!std::isfinite(rawStep) || rawStep <= 0.0)
    {
        return 0.0;
    }
    const double magnitude = std::pow(10.0,std::floor(std::log10(rawStep)));
    const double ratio = rawStep/magnitude;
    return magnitude * (ratio < 1.5 ? 1.0 : (ratio < 3.0 ? 2.0 : (ratio < 7.0 ? 5.0 : 10.0)));
}

//! Look of cards drawn over the 3D view.
struct OverlayCardStyle
{
    QColor cardColor;
    QColor cardBorderColor;
    QColor primaryColor;
    QColor secondaryColor;
    QFont labelFont;
    QFont titleFont;
    QFont smallFont;
    int offset;
    int padding;
    int gap;
    int lineHeight;
    int minCardWidth;
};

//! Card follows application color scheme, it is independent of the 3D view background.
static OverlayCardStyle findOverlayCardStyle(const QFont &font)
{
    const bool darkPalette = RIcon::isDarkPalette();

    OverlayCardStyle style;
    style.cardColor = darkPalette ? QColor(24,24,24,190) : QColor(255,255,255,230);
    style.cardBorderColor = darkPalette ? QColor(255,255,255,36) : QColor(0,0,0,30);
    style.primaryColor = darkPalette ? QColor(242,242,242) : QColor(28,28,28);
    style.secondaryColor = darkPalette ? QColor(168,168,168) : QColor(102,102,102);

    style.labelFont = font;
    style.titleFont = font;
    style.titleFont.setWeight(QFont::Medium);
    style.smallFont = font;
    if (style.smallFont.pointSizeF() > 0.0)
    {
        style.smallFont.setPointSizeF(style.smallFont.pointSizeF()*0.9);
    }

    const QFontMetrics labelMetrics(style.labelFont);
    style.offset = 10;
    style.padding = 8;
    style.gap = labelMetrics.height()/2 + 2;
    style.lineHeight = labelMetrics.height() + 2;
    style.minCardWidth = std::max(132,22*labelMetrics.averageCharWidth());

    return style;
}

//! Draw background and border of a card.
static void drawOverlayCard(QPainter &painter, const OverlayCardStyle &style, const QRect &rect)
{
    painter.setPen(style.cardBorderColor);
    painter.setBrush(style.cardColor);
    painter.drawRoundedRect(QRectF(rect).adjusted(0.5,0.5,-0.5,-0.5),8.0,8.0);
    painter.setBrush(Qt::NoBrush);
}

void GLWidget::drawValueRanges(QPainter &painter)
{
    R_LOG_TRACE_IN;
    const Model &rModel = Application::instance()->getSession()->getModel(this->getModelID());

    std::vector<uint> variableIndexes;
    for (uint i=0;i<rModel.getNVariables();i++)
    {
        if (rModel.getVariable(i).getVariableData().getDisplayValueRange())
        {
            variableIndexes.push_back(i);
        }
    }

    if (variableIndexes.empty())
    {
        R_LOG_TRACE_OUT;
        return;
    }

    int offset = 10;
    int nRanges = int(variableIndexes.size());

    // Legends share full height of the view.
    int cardHeight = (this->height() - offset*(nRanges+1))/nRanges;

    QPoint position(this->width()-offset,offset);

    for (int i=0;i<nRanges;i++)
    {
        const RVariable &rVariable = rModel.getVariable(variableIndexes[i]);

        std::vector<RR3Vector> pickedPositions;
        std::vector<double> pickedValues;

        const QVector<PickItem> &rPickItems = Application::instance()->getSession()->getPickList().getItems(this->getModelID());

        for (int j=0;j<rPickItems.size();j++)
        {
            QList<PickValue> vectorList = rModel.getPickedResultsValues(rPickItems[j]).values(rVariable.getType());

            for (int k=0;k<vectorList.size();k++)
            {
                pickedPositions.push_back(vectorList.at(k).getPosition());
                pickedValues.push_back(RRVector::euclideanNorm(vectorList.at(k).getValues()));
            }
        }

        this->drawValueRange(painter,
                             position,
                             cardHeight,
                             i == nRanges-1,
                             rVariable.getVariableData().getMinDisplayValue(),
                             rVariable.getVariableData().getMaxDisplayValue(),
                             pickedPositions,
                             pickedValues,
                             rVariable.getVariableData().getValueRangeName(),
                             rVariable.getName(),
                             rVariable.getUnits(),
                             rModel.getSmoothedVariable(rVariable.getType()));
    }
    R_LOG_TRACE_OUT;
}

void GLWidget::drawValueRange(QPainter &painter,
                              QPoint &position,
                              int cardHeight,
                              bool drawFooter,
                              double lowerValue,
                              double upperValue,
                              const std::vector<RR3Vector> &pickedPositions,
                              const std::vector<double> &pickedValues,
                              const QString &valueRangeFile,
                              const QString &valueRangeName,
                              const QString &valueRangeUnits,
                              const RSmoothedVariable *pSmoothedVariable)
{
    R_LOG_TRACE_IN;
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    const OverlayCardStyle style = findOverlayCardStyle(painter.font());

    // Leader lines to picked points run over the 3D view and have to contrast with its background.
    const QColor leaderColor = qGray(this->getGLDisplayProperties().getBgColor().rgb()) < 96 ? QColor(242,242,242) : QColor(28,28,28);

    const QFontMetrics labelMetrics(style.labelFont);
    const QFontMetrics titleMetrics(style.titleFont);
    const QFontMetrics smallMetrics(style.smallFont);

    int offset = style.offset;
    int padding = style.padding;
    int gap = style.gap;
    int barWidth = 12;
    int markerWidth = 6;
    int tickLength = 4;

    int cardWidth = style.minCardWidth;
    int contentWidth = cardWidth - 2*padding;

    const double maxAbsValue = std::max(std::abs(lowerValue),std::abs(upperValue));
    const ValueRangeScale scale = findValueRangeScale(maxAbsValue,valueRangeUnits);

    // Footer
    QString footerText;
    if (drawFooter)
    {
        const Model &rModel = Application::instance()->getSession()->getModel(this->getModelID());

        if (rModel.getTimeSolver().getEnabled())
        {
            footerText = tr("Time-step") + " " + QLocale().toString(rModel.getTimeSolver().getCurrentTimeStep()+1)
                       + QStringLiteral(" · ") + formatValueRangeQuantity(rModel.getTimeSolver().getComputedTime(),RVariable::getUnits(R_VARIABLE_TIME));
        }
        else if (rModel.getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_STRESS_MODAL)
        {
            footerText = tr("Mode") + " " + QLocale().toString(rModel.getProblemSetup().getModalSetup().getMode()+1)
                       + QStringLiteral(" · ") + formatValueRangeQuantity(rModel.getProblemSetup().getModalSetup().getFrequency(),RVariable::getUnits(R_VARIABLE_FREQUENCY));
        }
        else
        {
            footerText = tr("Steady state");
        }
    }

    // Averaging lowers peaks, range of original element values is always shown along smoothed values.
    QString smoothedText;
    if (pSmoothedVariable)
    {
        const double elementMin = pSmoothedVariable->elementMinValue/scale.factor;
        const double elementMax = pSmoothedVariable->elementMaxValue/scale.factor;
        const int elementDecimals = findValueRangeDecimals(elementMin,elementMax);
        smoothedText = tr("Smoothed. Element range: %1 to %2").arg(formatValueRangeNumber(elementMin,elementDecimals),
                                                                   formatValueRangeNumber(elementMax,elementDecimals));
    }

    const QRect wrapRect(0,0,contentWidth,this->height());
    int titleHeight = titleMetrics.boundingRect(wrapRect,Qt::TextWordWrap,valueRangeName).height();
    int unitsHeight = scale.units.isEmpty() ? 0 : smallMetrics.height();
    int smoothedHeight = smoothedText.isEmpty() ? 0 : smallMetrics.boundingRect(wrapRect,Qt::TextWordWrap,smoothedText).height();
    int footerHeight = footerText.isEmpty() ? 0 : smallMetrics.boundingRect(wrapRect,Qt::TextWordWrap,footerText).height();
    int textsBelowBarHeight = (smoothedHeight > 0 ? gap + smoothedHeight : 0) + (footerHeight > 0 ? gap + footerHeight : 0);

    // Bar takes all height not used by texts. When too small the legend grows over the requested height.
    int barHeight = std::max(40,cardHeight - (2*padding + titleHeight + unitsHeight + gap + textsBelowBarHeight));
    cardHeight = 2*padding + titleHeight + unitsHeight + gap + barHeight + textsBelowBarHeight;

    // Continue in next column when the legend does not fit.
    if (position.y() > offset && position.y() + cardHeight > this->height() - offset)
    {
        position = QPoint(position.x() - cardWidth - offset,offset);
    }

    int cardX = position.x() - cardWidth;
    int cardY = position.y();
    int contentX = cardX + padding;

    position.ry() += cardHeight + offset;

    // Card
    painter.setPen(style.cardBorderColor);
    painter.setBrush(style.cardColor);
    painter.drawRoundedRect(QRectF(cardX+0.5,cardY+0.5,cardWidth-1,cardHeight-1),8.0,8.0);
    painter.setBrush(Qt::NoBrush);

    // Title and units
    int textY = cardY + padding;
    painter.setFont(style.titleFont);
    painter.setPen(style.primaryColor);
    painter.drawText(QRect(contentX,textY,contentWidth,titleHeight),Qt::TextWordWrap,valueRangeName);
    textY += titleHeight;

    if (unitsHeight > 0)
    {
        painter.setFont(style.smallFont);
        painter.setPen(style.secondaryColor);
        painter.drawText(QRect(contentX,textY,contentWidth,unitsHeight),Qt::AlignLeft,scale.units);
        textY += unitsHeight;
    }

    // Color bar
    int barX = contentX + markerWidth;
    int barY = textY + gap;
    int barBottom = barY + barHeight;

    const int nBands = ColorScale::getBandCount(valueRangeFile);

    // Position of the edge between bands.
    auto bandEdgeToY = [&](int edge)
    {
        return barBottom - qRound(double(barHeight)*double(edge)/double(nBands));
    };

    QPainterPath barPath;
    barPath.addRoundedRect(QRectF(barX,barY,barWidth,barHeight),3.0,3.0);
    painter.setClipPath(barPath);
    if (nBands > 0)
    {
        static QHash<QString,QList<QColor>> barBandColors;
        if (!barBandColors.contains(valueRangeFile))
        {
            barBandColors.insert(valueRangeFile,ColorScale::getBandColors(valueRangeFile));
        }
        const QList<QColor> bandColors = barBandColors.value(valueRangeFile);

        for (int i=0;i<bandColors.size();i++)
        {
            painter.fillRect(barX,bandEdgeToY(i+1),barWidth,bandEdgeToY(i)-bandEdgeToY(i+1),bandColors.at(i));
        }
        if (ColorScale::getBandOutline(valueRangeFile))
        {
            for (int i=1;i<bandColors.size();i++)
            {
                painter.fillRect(barX,bandEdgeToY(i),barWidth,1,ColorScale::findBandLineColor(bandColors.at(i-1),bandColors.at(i)));
            }
        }
    }
    else
    {
        static QHash<QString,QImage> barImages;
        if (!barImages.contains(valueRangeFile))
        {
            QTransform t;
            t.rotate(-90.0);
            barImages.insert(valueRangeFile,QImage(valueRangeFile).transformed(t));
        }
        painter.drawImage(QRect(barX,barY,barWidth,barHeight),barImages.value(valueRangeFile));
    }
    painter.setClipping(false);

    // Labels
    const double range = upperValue - lowerValue;
    auto valueToY = [&](double value)
    {
        double fraction = (range > 0.0) ? (value - lowerValue)/range : 0.0;
        return barBottom - qRound(double(barHeight)*std::clamp(fraction,0.0,1.0));
    };

    int labelX = barX + barWidth + tickLength + 3;
    int labelWidth = cardX + cardWidth - padding - labelX;
    int labelHeight = labelMetrics.height();

    auto drawLabel = [&](int y, const QString &text)
    {
        painter.drawLine(barX+barWidth,y,barX+barWidth+tickLength,y);
        painter.drawText(QRect(labelX,y-labelHeight/2,labelWidth,labelHeight),Qt::AlignLeft|Qt::AlignVCenter,text);
    };

    const double scaledLower = lowerValue/scale.factor;
    const double scaledUpper = upperValue/scale.factor;

    const int minLabelDistance = labelHeight + labelHeight/3;

    // Intermediate ticks at round values, those too close to minimum and maximum are skipped.
    const double tickStep = (nBands > 0) ? 0.0 : findValueRangeTickStep(scaledUpper-scaledLower,std::clamp(barHeight/(3*labelHeight),2,10));
    if (nBands > 0 && range > 0.0)
    {
        // Ticks of a stepped scale are at band edges, labels which would overlap are left out.
        const int bandDecimals = findValueRangeDecimals(scaledLower,scaledUpper);

        painter.setFont(style.labelFont);
        painter.setPen(style.secondaryColor);
        int lastLabelY = barBottom;
        for (int i=1;i<nBands;i++)
        {
            const int tickY = bandEdgeToY(i);
            const bool drawText = (lastLabelY - tickY >= minLabelDistance && tickY - barY >= minLabelDistance);
            drawLabel(tickY,drawText ? formatValueRangeNumber(scaledLower + (scaledUpper-scaledLower)*double(i)/double(nBands),bandDecimals) : QString());
            if (drawText)
            {
                lastLabelY = tickY;
            }
        }
    }
    if (tickStep > 0.0)
    {
        int tickDecimals = std::clamp(-int(std::floor(std::log10(tickStep))),0,6);

        painter.setFont(style.labelFont);
        painter.setPen(style.secondaryColor);
        for (double i=std::ceil(scaledLower/tickStep);i*tickStep<scaledUpper;i+=1.0)
        {
            const double tickValue = i*tickStep;
            int tickY = valueToY(tickValue*scale.factor);
            if (tickY - barY >= minLabelDistance && barBottom - tickY >= minLabelDistance)
            {
                drawLabel(tickY,formatValueRangeNumber(tickValue,tickDecimals));
            }
        }
    }

    // Minimum and maximum
    const int endDecimals = findValueRangeDecimals(scaledLower,scaledUpper);
    painter.setFont(style.titleFont);
    painter.setPen(style.primaryColor);
    drawLabel(barY,formatValueRangeNumber(scaledUpper,endDecimals));
    drawLabel(barBottom,formatValueRangeNumber(scaledLower,endDecimals));

    // Texts below the bar
    int belowBarY = barBottom + gap;
    painter.setFont(style.smallFont);
    painter.setPen(style.secondaryColor);
    if (smoothedHeight > 0)
    {
        painter.drawText(QRect(contentX,belowBarY,contentWidth,smoothedHeight),Qt::TextWordWrap,smoothedText);
        belowBarY += smoothedHeight + gap;
    }
    if (footerHeight > 0)
    {
        painter.drawText(QRect(contentX,belowBarY,contentWidth,footerHeight),Qt::TextWordWrap,footerText);
    }

    // Picked values
    painter.setFont(style.labelFont);
    const int pickedDecimals = findValueRangeDecimals(scaledLower,scaledUpper);
    for (uint i=0;i<pickedValues.size();i++)
    {
        int pickedY = valueToY(pickedValues[i]);

        QPoint pickPosition;
        this->convertModelToScreen(pickedPositions[i],pickPosition);

        painter.setPen(leaderColor);
        painter.drawLine(barX-markerWidth,pickedY,pickPosition.x(),pickPosition.y());

        const QPointF marker[3] = { QPointF(barX,pickedY),
                                    QPointF(barX-markerWidth,pickedY-4),
                                    QPointF(barX-markerWidth,pickedY+4) };
        painter.setPen(Qt::NoPen);
        painter.setBrush(style.primaryColor);
        painter.drawPolygon(marker,3);

        painter.setPen(style.primaryColor);
        painter.setBrush(style.cardColor);
        painter.drawEllipse(QPointF(pickPosition),3.5,3.5);

        // Value next to the picked point
        const QString pickedText = formatValueRangeNumber(pickedValues[i]/scale.factor,pickedDecimals)
                                 + (scale.units.isEmpty() ? QString() : " " + scale.units);
        int chipWidth = labelMetrics.horizontalAdvance(pickedText) + 12;
        int chipHeight = labelHeight + 4;
        int chipX = std::clamp(pickPosition.x() - chipWidth/2,offset,std::max(offset,this->width()-chipWidth-offset));
        int chipY = std::clamp(pickPosition.y() - chipHeight - 8,offset,std::max(offset,this->height()-chipHeight-offset));
        const QRect chipRect(chipX,chipY,chipWidth,chipHeight);

        painter.setPen(style.cardBorderColor);
        painter.drawRoundedRect(QRectF(chipRect).adjusted(0.5,0.5,-0.5,-0.5),4.0,4.0);
        painter.setPen(style.primaryColor);
        painter.drawText(chipRect,Qt::AlignCenter,pickedText);
        painter.setBrush(Qt::NoBrush);
    }

    painter.restore();
    R_LOG_TRACE_OUT;
}

void GLWidget::drawLocalAxis(QPainter &painter)
{
    R_LOG_TRACE_IN;
    if (!this->displayProperties.getDrawLocalAxis())
    {
        R_LOG_TRACE_OUT;
        return;
    }

    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);

    const QPointF center(GLWidget::lAxisWpWidth/2.0,this->height()-GLWidget::lAxisWpHeight/2.0);

    double axisLength = 30.0;
    double arrowLength = 6.0;
    double arrowHalfWidth = 2.5;
    double labelDistance = 9.0;

    struct AxisArrow
    {
        QPointF direction;
        double depth;
        QColor color;
        QString label;
    };

    // Same colors as global axis.
    const QColor axisColors[3] = { QColor(Qt::red), QColor(Qt::green), QColor(Qt::blue) };
    const QString axisLabels[3] = { "X", "Y", "Z" };

    // Matrix columns are axis directions in view space with Z pointing to the viewer.
    std::vector<AxisArrow> axisArrows;
    for (int i=0;i<3;i++)
    {
        axisArrows.push_back({QPointF(this->lMatrix[4*i],-this->lMatrix[4*i+1]),this->lMatrix[4*i+2],axisColors[i],axisLabels[i]});
    }

    // Arrows further from the viewer are drawn first and fainter.
    std::stable_sort(axisArrows.begin(),axisArrows.end(),[](const AxisArrow &a, const AxisArrow &b) { return a.depth < b.depth; });

    QFont labelFont(painter.font());
    labelFont.setPixelSize(11);
    labelFont.setWeight(QFont::Medium);
    painter.setFont(labelFont);

    for (const AxisArrow &axisArrow : axisArrows)
    {
        QColor color(axisArrow.color);
        color.setAlphaF(axisArrow.depth < 0.0 ? 0.6f : 1.0f);

        const QPointF tip = center + axisLength*axisArrow.direction;
        const double projectedLength = std::hypot(axisArrow.direction.x(),axisArrow.direction.y());

        // Label of an axis pointing along the view direction is moved aside.
        QPointF labelDirection(0.7071,-0.7071);

        if (projectedLength > 0.15)
        {
            labelDirection = axisArrow.direction/projectedLength;
            const QPointF normal(-labelDirection.y(),labelDirection.x());
            const QPointF arrowBase = tip - arrowLength*labelDirection;
            const QPointF arrow[3] = { tip,
                                       arrowBase + arrowHalfWidth*normal,
                                       arrowBase - arrowHalfWidth*normal };

            painter.setPen(QPen(color,1.5,Qt::SolidLine,Qt::FlatCap));
            painter.drawLine(center,arrowBase);
            painter.setPen(Qt::NoPen);
            painter.setBrush(color);
            painter.drawPolygon(arrow,3);
        }
        else
        {
            painter.setPen(Qt::NoPen);
            painter.setBrush(color);
            painter.drawEllipse(center,2.0,2.0);
        }

        const QPointF labelCenter = tip + labelDistance*labelDirection;
        painter.setPen(color);
        painter.drawText(QRectF(labelCenter.x()-8.0,labelCenter.y()-8.0,16.0,16.0),Qt::AlignCenter,axisArrow.label);
    }

    painter.restore();
    R_LOG_TRACE_OUT;
}

void GLWidget::drawMessageBox(QPainter &painter)
{
    R_LOG_TRACE_IN;
    const Model &rModel = Application::instance()->getSession()->getModel(this->getModelID());

    // Visible entities in the same order as in the model tree.
    struct EntityName
    {
        QString name;
        QColor color;
        bool selected;
    };
    QList<EntityName> entityNames;

    const REntityGroupType treeOrder[] = { R_ENTITY_GROUP_POINT,
                                           R_ENTITY_GROUP_LINE,
                                           R_ENTITY_GROUP_SURFACE,
                                           R_ENTITY_GROUP_VOLUME,
                                           R_ENTITY_GROUP_CUT,
                                           R_ENTITY_GROUP_ISO,
                                           R_ENTITY_GROUP_STREAM_LINE,
                                           R_ENTITY_GROUP_SCALAR_FIELD,
                                           R_ENTITY_GROUP_VECTOR_FIELD };
    for (REntityGroupType entityType : treeOrder)
    {
        uint nEntities = 0;
        switch (entityType)
        {
            case R_ENTITY_GROUP_POINT:        nEntities = rModel.getNPoints();       break;
            case R_ENTITY_GROUP_LINE:         nEntities = rModel.getNLines();        break;
            case R_ENTITY_GROUP_SURFACE:      nEntities = rModel.getNSurfaces();     break;
            case R_ENTITY_GROUP_VOLUME:       nEntities = rModel.getNVolumes();      break;
            case R_ENTITY_GROUP_CUT:          nEntities = rModel.getNCuts();         break;
            case R_ENTITY_GROUP_ISO:          nEntities = rModel.getNIsos();         break;
            case R_ENTITY_GROUP_STREAM_LINE:  nEntities = rModel.getNStreamLines();  break;
            case R_ENTITY_GROUP_SCALAR_FIELD: nEntities = rModel.getNScalarFields(); break;
            case R_ENTITY_GROUP_VECTOR_FIELD: nEntities = rModel.getNVectorFields(); break;
            default: break;
        }
        for (uint i=0;i<nEntities;i++)
        {
            const REntityGroup *pEntityGroup = rModel.getEntityGroupPtr(rModel.getEntityGroupID(entityType,i));
            if (!pEntityGroup->getData().getVisible())
            {
                continue;
            }
            int r, g, b, a;
            pEntityGroup->getData().getColor(r,g,b,a);
            entityNames.append({pEntityGroup->getName(),QColor(r,g,b),pEntityGroup->getData().getSelected()});
        }
    }

    // Boundary conditions whose symbols are drawn, each type is listed once.
    QList<RBoundaryConditionType> boundaryConditionTypes;
    const RProblemTypeMask problemTypeMask = rModel.getProblemTaskTree().getProblemTypeMask();
    const REntityGroupType elementGroupTypes[] = { R_ENTITY_GROUP_POINT, R_ENTITY_GROUP_LINE, R_ENTITY_GROUP_SURFACE, R_ENTITY_GROUP_VOLUME };
    for (REntityGroupType entityType : elementGroupTypes)
    {
        uint nEntities = 0;
        switch (entityType)
        {
            case R_ENTITY_GROUP_POINT:   nEntities = rModel.getNPoints();   break;
            case R_ENTITY_GROUP_LINE:    nEntities = rModel.getNLines();    break;
            case R_ENTITY_GROUP_SURFACE: nEntities = rModel.getNSurfaces(); break;
            case R_ENTITY_GROUP_VOLUME:  nEntities = rModel.getNVolumes();  break;
            default: break;
        }
        for (uint i=0;i<nEntities;i++)
        {
            const RElementGroup *pElementGroup = rModel.getElementGroupPtr(rModel.getEntityGroupID(entityType,i));
            if (!pElementGroup->getData().getVisible() || !pElementGroup->getData().getDrawBoundaryConditions())
            {
                continue;
            }
            for (uint j=0;j<pElementGroup->getNBoundaryConditions();j++)
            {
                const RBoundaryConditionType type = pElementGroup->getBoundaryCondition(j).getType();
                if ((RBoundaryCondition::getProblemTypeMask(type) & problemTypeMask)
                    && GLBoundaryConditions::findCategory(type) != GLBoundaryConditions::None
                    && !boundaryConditionTypes.contains(type))
                {
                    boundaryConditionTypes.append(type);
                }
            }
        }
    }

    // Messages following the entity list.
    QList<QString> messages;

    if (rModel.getNSlivers() > 0)
    {
        messages.push_back("W: " + tr("Number of sliver elements") +": " + QLocale().toString(rModel.getNSlivers()));
    }
    if (rModel.getNIntersected() > 0)
    {
        messages.push_back("E: " + tr("Number of intersected elements") +": " + QLocale().toString(rModel.getNIntersected()));
    }
    if (rModel.getNHoleElements() > 0)
    {
        messages.push_back("E: " + tr("Number of hole elements") +": " + QLocale().toString(rModel.getNHoleElements()));
    }

    const PickList &rPickList = Application::instance()->getSession()->getPickList();
    if (!rPickList.isEmpty())
    {
        messages.append(tr("Picked entities") + ":");

        const Model &rModel = Application::instance()->getSession()->getModel(this->modelID);
        QVector<PickItem> pickItems = rPickList.getItems(this->modelID);
        std::vector<REntityGroupType> entityTypes = REntityGroup::getAllTypes();
        for (uint i=0;i<entityTypes.size();i++)
        {
            QMultiMap<QString,uint> pickedEntities;
            for (int j=0;j<pickItems.size();j++)
            {
                if (pickItems.at(j).getEntityID().getType() == entityTypes[i])
                {
                    if (pickItems.at(j).getItemType() == PICK_ITEM_HOLE_ELEMENT)
                    {
                        const QString eName = tr("Hole edge");
                        pickedEntities.insert(eName,pickedEntities.value(eName,0)+1);
                    }
                    else
                    {
                        if (pickItems.at(j).getEntityID().getType() != R_ENTITY_GROUP_NONE)
                        {
                            uint gid = rModel.getEntityGroupID(pickItems.at(j).getEntityID().getType(),pickItems.at(j).getEntityID().getEid());
                            const QString eName = rModel.getEntityGroupPtr(gid)->getName();
                            pickedEntities.insert(eName,pickedEntities.value(eName,0)+1);
                        }
                    }
                }
            }

            if (!pickedEntities.isEmpty())
            {
                QList<QString> pickedEntityNames = pickedEntities.uniqueKeys();

                foreach (const QString &pickedEntityName, pickedEntityNames)
                {
                    messages.append("    " + REntityGroup::getTypeName(entityTypes[i]) + ":  " + pickedEntityName + "    (" + QLocale().toString(pickedEntities.value(pickedEntityName)) + ")");
                }
            }
        }
    }

    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);

    const OverlayCardStyle style = findOverlayCardStyle(QGuiApplication::font());
    const QFontMetrics labelMetrics(style.labelFont);
    const QFontMetrics titleMetrics(style.titleFont);
    const QFontMetrics smallMetrics(style.smallFont);

    const int lineHeight = style.lineHeight;
    const int titleHeight = titleMetrics.height();
    const int maxCardWidth = std::max(style.minCardWidth,this->width()/3);

    // Cards are stacked between the top of the view and the local axis.
    const int availableHeight = this->height() - GLWidget::lAxisWpHeight - 2*style.offset;

    // Height of cards without their lists.
    const int descriptionHeight = rModel.getDescription().isEmpty() ? 0 : smallMetrics.height();
    const int messagesHeight = messages.isEmpty() ? 0 : style.gap + lineHeight*int(messages.size());
    const int modelCardBaseHeight = 2*style.padding + titleHeight + descriptionHeight + messagesHeight;
    const int boundaryConditionCardBaseHeight = 2*style.padding + titleHeight + style.gap;

    // Boundary conditions are placed below the entities, or next to them when both do not fit.
    const int nEntities = int(entityNames.size());
    const int nBoundaryConditions = int(boundaryConditionTypes.size());
    const bool boundaryConditionsBelow = (nBoundaryConditions == 0)
                                      || (modelCardBaseHeight + (nEntities > 0 ? style.gap + lineHeight*nEntities : 0)
                                          + style.offset + boundaryConditionCardBaseHeight + lineHeight*nBoundaryConditions <= availableHeight);

    // Last line of a list which does not fit is used for the number of hidden items.
    auto fitList = [](int nItems, int maxLines, int &nShown, int &nHidden)
    {
        nShown = nItems;
        nHidden = 0;
        if (nItems > maxLines)
        {
            nShown = std::max(0,maxLines-1);
            nHidden = (maxLines > 0) ? nItems - nShown : 0;
        }
    };

    int nShownEntities = 0;
    int nHiddenEntities = 0;
    fitList(nEntities,(availableHeight - modelCardBaseHeight - style.gap)/lineHeight,nShownEntities,nHiddenEntities);

    int nShownBoundaryConditions = 0;
    int nHiddenBoundaryConditions = 0;
    fitList(nBoundaryConditions,(availableHeight - boundaryConditionCardBaseHeight)/lineHeight,nShownBoundaryConditions,nHiddenBoundaryConditions);

    const int nEntityLines = nShownEntities + (nHiddenEntities > 0 ? 1 : 0);
    const int nBoundaryConditionLines = nShownBoundaryConditions + (nHiddenBoundaryConditions > 0 ? 1 : 0);

    const QString moreEntitiesText = "+ " + QLocale().toString(nHiddenEntities) + " " + tr("more");
    const QString moreBoundaryConditionsText = "+ " + QLocale().toString(nHiddenBoundaryConditions) + " " + tr("more");

    // Text is elided when it does not fit in the card.
    auto drawLine = [&painter](const QFontMetrics &metrics, int x, int y, int width, int height, const QString &text)
    {
        painter.drawText(QRect(x,y,width,height),Qt::AlignLeft|Qt::AlignVCenter,metrics.elidedText(text,Qt::ElideRight,width));
    };

    const int markerSize = labelMetrics.ascent();
    const int markerGap = markerSize/2;

    // Model card
    int modelContentWidth = std::max(titleMetrics.horizontalAdvance(rModel.getName()),smallMetrics.horizontalAdvance(rModel.getDescription()));
    for (int i=0;i<nShownEntities;i++)
    {
        modelContentWidth = std::max(modelContentWidth,markerSize + markerGap + labelMetrics.horizontalAdvance(entityNames.at(i).name));
    }
    if (nHiddenEntities > 0)
    {
        modelContentWidth = std::max(modelContentWidth,labelMetrics.horizontalAdvance(moreEntitiesText));
    }
    for (int i=0;i<messages.size();i++)
    {
        modelContentWidth = std::max(modelContentWidth,labelMetrics.horizontalAdvance(messages[i]));
    }

    // Boundary condition card width
    const QString boundaryConditionsTitle = tr("Boundary conditions");

    // Symbol column is wide enough for text tags of scalar conditions.
    QFont tagFont(style.labelFont);
    tagFont.setBold(true);
    const QFontMetrics tagMetrics(tagFont);
    int symbolColumnWidth = markerSize;
    for (int i=0;i<nShownBoundaryConditions;i++)
    {
        if (GLBoundaryConditions::findCategory(boundaryConditionTypes.at(i)) == GLBoundaryConditions::Scalar)
        {
            symbolColumnWidth = std::max(symbolColumnWidth,tagMetrics.horizontalAdvance(GLBoundaryConditions::getTag(boundaryConditionTypes.at(i))));
        }
    }

    int boundaryConditionContentWidth = titleMetrics.horizontalAdvance(boundaryConditionsTitle);
    for (int i=0;i<nShownBoundaryConditions;i++)
    {
        boundaryConditionContentWidth = std::max(boundaryConditionContentWidth,symbolColumnWidth + markerGap + labelMetrics.horizontalAdvance(RBoundaryCondition::getName(boundaryConditionTypes.at(i))));
    }
    if (nHiddenBoundaryConditions > 0)
    {
        boundaryConditionContentWidth = std::max(boundaryConditionContentWidth,labelMetrics.horizontalAdvance(moreBoundaryConditionsText));
    }

    int modelCardWidth = std::clamp(modelContentWidth + 2*style.padding,style.minCardWidth,maxCardWidth);
    int boundaryConditionCardWidth = std::clamp(boundaryConditionContentWidth + 2*style.padding,style.minCardWidth,maxCardWidth);

    // Cards placed below each other have the same width.
    if (boundaryConditionsBelow && nBoundaryConditionLines > 0)
    {
        modelCardWidth = boundaryConditionCardWidth = std::max(modelCardWidth,boundaryConditionCardWidth);
    }

    const int modelCardHeight = modelCardBaseHeight + (nEntityLines > 0 ? style.gap + lineHeight*nEntityLines : 0);
    const int modelTextWidth = modelCardWidth - 2*style.padding;
    const int modelTextX = style.offset + style.padding;

    drawOverlayCard(painter,style,QRect(style.offset,style.offset,modelCardWidth,modelCardHeight));

    // Model name and description.
    int textY = style.offset + style.padding;
    painter.setFont(style.titleFont);
    painter.setPen(style.primaryColor);
    drawLine(titleMetrics,modelTextX,textY,modelTextWidth,titleHeight,rModel.getName());
    textY += titleHeight;

    if (descriptionHeight > 0)
    {
        painter.setFont(style.smallFont);
        painter.setPen(style.secondaryColor);
        drawLine(smallMetrics,modelTextX,textY,modelTextWidth,descriptionHeight,rModel.getDescription());
        textY += descriptionHeight;
    }

    // Entity list, entities which are not selected are drawn 40% transparent.
    painter.setFont(style.labelFont);
    if (nEntityLines > 0)
    {
        textY += style.gap;
    }
    for (int i=0;i<nShownEntities;i++)
    {
        const EntityName &entityName = entityNames.at(i);
        painter.setOpacity(entityName.selected ? 1.0 : 0.4);

        // Entity color square in front of the entity name.
        painter.setPen(style.secondaryColor);
        painter.setBrush(entityName.color);
        painter.drawRoundedRect(QRectF(modelTextX+0.5,textY+(lineHeight-markerSize)/2+0.5,markerSize-1,markerSize-1),2.0,2.0);
        painter.setBrush(Qt::NoBrush);

        painter.setPen(style.primaryColor);
        drawLine(labelMetrics,modelTextX+markerSize+markerGap,textY,modelTextWidth-markerSize-markerGap,lineHeight,entityName.name);
        textY += lineHeight;
    }
    painter.setOpacity(1.0);
    if (nHiddenEntities > 0)
    {
        painter.setPen(style.secondaryColor);
        drawLine(labelMetrics,modelTextX,textY,modelTextWidth,lineHeight,moreEntitiesText);
        textY += lineHeight;
    }

    // Remaining messages.
    if (!messages.isEmpty())
    {
        textY += style.gap;
        painter.setPen(style.primaryColor);
        for (int i=0;i<messages.size();i++)
        {
            drawLine(labelMetrics,modelTextX,textY,modelTextWidth,lineHeight,messages[i]);
            textY += lineHeight;
        }
    }

    // Boundary condition card, symbols are drawn in front of the names.
    if (nBoundaryConditionLines > 0)
    {
        const int cardWidth = boundaryConditionCardWidth;
        const int cardHeight = boundaryConditionCardBaseHeight + lineHeight*nBoundaryConditionLines;
        const int cardX = boundaryConditionsBelow ? style.offset : style.offset + modelCardWidth + style.offset;
        const int cardY = boundaryConditionsBelow ? style.offset + modelCardHeight + style.offset : style.offset;
        const int listX = cardX + style.padding;
        const int listWidth = cardWidth - 2*style.padding;

        drawOverlayCard(painter,style,QRect(cardX,cardY,cardWidth,cardHeight));

        int listY = cardY + style.padding;
        painter.setFont(style.titleFont);
        painter.setPen(style.primaryColor);
        drawLine(titleMetrics,listX,listY,listWidth,titleHeight,boundaryConditionsTitle);
        listY += titleHeight + style.gap;

        painter.setFont(style.labelFont);
        for (int i=0;i<nShownBoundaryConditions;i++)
        {
            GLBoundaryConditions::drawSymbol(painter,QRectF(listX,listY+(lineHeight-markerSize)/2,symbolColumnWidth,markerSize),boundaryConditionTypes.at(i));
            painter.setPen(style.primaryColor);
            drawLine(labelMetrics,listX+symbolColumnWidth+markerGap,listY,listWidth-symbolColumnWidth-markerGap,lineHeight,RBoundaryCondition::getName(boundaryConditionTypes.at(i)));
            listY += lineHeight;
        }
        if (nHiddenBoundaryConditions > 0)
        {
            painter.setPen(style.secondaryColor);
            drawLine(labelMetrics,listX,listY,listWidth,lineHeight,moreBoundaryConditionsText);
        }
    }

    painter.restore();
    R_LOG_TRACE_OUT;
}

void GLWidget::drawInfoBox(QPainter &painter)
{
    R_LOG_TRACE_IN;
    const QStringList messages = this->findInfoMessages();

    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);

    const OverlayCardStyle style = findOverlayCardStyle(QGuiApplication::font());
    const QFontMetrics labelMetrics(style.labelFont);

    // Text is placed beside the local axis and leaves space for the value range on the right.
    const int textX = GLWidget::lAxisWpWidth;
    const int textBottom = this->height() - style.offset;
    const int textWidth = std::max(0,this->width() - textX - style.minCardWidth - 2*style.offset);

    // The background gradient lightens the view towards the bottom.
    QColor bgColor = this->getGLDisplayProperties().getBgColor();
    if (this->getGLDisplayProperties().getBgGradient() && this->height() > 0)
    {
        const double viewY = 1.0 - 2.0*double(textBottom - style.lineHeight/2)/double(this->height());
        const double whiteFraction = std::clamp((0.3 - viewY)/1.3,0.0,1.0)*100.0/255.0;
        bgColor = QColor::fromRgbF(bgColor.redF() + (1.0-bgColor.redF())*whiteFraction,
                                   bgColor.greenF() + (1.0-bgColor.greenF())*whiteFraction,
                                   bgColor.blueF() + (1.0-bgColor.blueF())*whiteFraction);
    }

    painter.setFont(style.labelFont);
    painter.setPen(qGray(bgColor.rgb()) < 128 ? QColor(255,255,255) : QColor(0,0,0));
    for (int i=0;i<messages.size();i++)
    {
        const int textY = textBottom - style.lineHeight*int(messages.size()-i);
        painter.drawText(QRect(textX,textY,textWidth,style.lineHeight),
                         Qt::AlignLeft|Qt::AlignVCenter,
                         labelMetrics.elidedText(messages[i],Qt::ElideRight,textWidth));
    }

    painter.restore();
    R_LOG_TRACE_OUT;
}

QStringList GLWidget::findInfoMessages() const
{
    QStringList messages;

    QStringList actionMessage;
    QString keyMouseMessage(this->actionEvent.getKeyMouseCombination());
    QString eventMessage(GLActionEvent::toString(this->actionEvent.getType()));

    if (keyMouseMessage.length() != 0)
    {
        actionMessage.append(keyMouseMessage);
    }
    if (eventMessage.length() != 0)
    {
        actionMessage.append(eventMessage);
    }
    if (actionMessage.size() > 0)
    {
        messages.append(tr("Action") + ": " + actionMessage.join(" - "));
    }

    messages.append(tr("Zoom") + ": " + QLocale().toString(double(this->scale))
                    + QStringLiteral("  |  ") + tr("Model draw time") + ": " + QLocale().toString(this->modelDrawTime) + " [ms]");

    return messages;
}

void GLWidget::applyTransformations()
{
    R_LOG_TRACE_IN;

    // Compose incremental transforms into a delta matrix — no GL matrix-stack calls.
    QMatrix4x4 delta;
    if (this->dtx != 0.0f || this->dty != 0.0f || this->dtz != 0.0f)
    {
        delta.translate(this->dtx, this->dty, this->dtz);
    }
    if (this->drx != 0.0f)
    {
        delta.rotate(this->drx, 1.0f, 0.0f, 0.0f);
    }
    if (this->dry != 0.0f)
    {
        delta.rotate(this->dry, 0.0f, 1.0f, 0.0f);
    }
    if (this->dscale != 0.0f && this->dscale != -1.0f)
    {
        this->scale *= 1.0f + this->dscale;
        if (this->scale < 1e4f)
        {
            delta.scale(1.0f + this->dscale, 1.0f + this->dscale, 1.0f + this->dscale);
        }
        else
        {
            this->scale /= 1.0f + this->dscale;
        }
    }

    // Compose: new_gMatrix = delta * old_gMatrix (no glGetDoublev readback).
    QMatrix4x4 gNew = delta * matrixFromGL(this->gMatrix);
    matrixToGL(gNew, this->gMatrix);

    R_LOG_TRACE_OUT;
}

void GLWidget::processActionEvent()
{
    R_LOG_TRACE_IN;

    GLActionEvent::Type glActionEventType = this->actionEvent.getType();

    if (glActionEventType == GLActionEvent::PickClear)
    {
        Application::instance()->getSession()->getPickList().clear();
        if (Application::instance()->getSession()->getModel(this->modelID).getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_RADIATIVE_HEAT)
        {
            // If problem type is radiation surface normal list will be always regenerated if mouse pick happens.
            for (uint i=0;i<Application::instance()->getSession()->getModel(this->modelID).getNSurfaces();i++)
            {
                this->getGLModelList().getGlSurfaceList(i).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
        }
        R_LOG_TRACE_OUT;
        return;
    }

    if (glActionEventType != GLActionEvent::PickElement &&
        glActionEventType != GLActionEvent::PickNode &&
        glActionEventType != GLActionEvent::PickHoleElement)
    {
        R_LOG_TRACE_OUT;
        return;
    }

    RR3Vector pickRayPosition;
    RR3Vector pickRayDirection;

    this->calculatePickRay(this->bpStart,this->calculateViewDepth(),pickRayPosition,pickRayDirection,true);

    PickItem pickItem;
    bool pickFound = false;
    double pickTolerance = 0.01 / double((this->mscale * this->scale));

    if (glActionEventType == GLActionEvent::PickElement)
    {
        pickFound = Application::instance()->getSession()->getModel(this->modelID).findPickedElement(pickRayPosition,pickRayDirection,pickTolerance,pickItem);
    }
    else if (glActionEventType == GLActionEvent::PickNode)
    {
        pickFound = Application::instance()->getSession()->getModel(this->modelID).findPickedNode(pickRayPosition,pickRayDirection,pickTolerance,pickItem);
        RLogger::trace("Pick node: %s (tolerance = %g).\n",pickFound ? "found" : "not found",pickTolerance);
    }
    else if (glActionEventType == GLActionEvent::PickHoleElement)
    {
        pickFound = Application::instance()->getSession()->getModel(this->modelID).findPickedHoleElement(pickRayPosition,pickRayDirection,pickTolerance,pickItem);
    }

    if (pickFound)
    {
        static bool itemAdded = false;
        bool actionTypeChanged = this->actionEvent.getChanged();

        if (actionTypeChanged)
        {
            itemAdded = Application::instance()->getSession()->getPickList().registerItem(pickItem);
        }
        else
        {
            if (itemAdded)
            {
                Application::instance()->getSession()->getPickList().addItem(pickItem);
            }
            else
            {
                Application::instance()->getSession()->getPickList().removeItem(pickItem);
            }
        }

        if (Application::instance()->getSession()->getModel(this->modelID).getProblemTaskTree().getProblemTypeMask() & R_PROBLEM_RADIATIVE_HEAT)
        {
            // If problem type is radiation surface normal list will be always regenerated if mouse pick happens.
            for (uint i=0;i<Application::instance()->getSession()->getModel(this->modelID).getNSurfaces();i++)
            {
                this->getGLModelList().getGlSurfaceList(i).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
        }
    }
    R_LOG_TRACE_OUT;
}

void GLWidget::mousePressEvent(QMouseEvent *mouseEvent)
{
    R_LOG_TRACE_IN;
    this->actionEvent.setMouseEvent(mouseEvent,false);
    this->bpStart = mouseEvent->pos();

    this->processActionEvent();

    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::mouseReleaseEvent(QMouseEvent *mouseEvent)
{
    R_LOG_TRACE_IN;
    this->actionEvent.setMouseEvent(mouseEvent,true);
    this->bpEnd = mouseEvent->pos();
    this->showRotationSphere = false;

    if (this->actionEvent.getType() == GLActionEvent::Translate)
    {
        this->dtx =   2 * (this->bpEnd.x() - this->bpStart.x()) / float(this->width());
        this->dty = - 2 * (this->bpEnd.y() - this->bpStart.y()) / float(this->width());
        this->dtz = 0.0;
    }

    this->bpStart = this->bpEnd;

    this->processActionEvent();
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::mouseMoveEvent(QMouseEvent *mouseEvent)
{
    R_LOG_TRACE_IN;
    this->actionEvent.setMouseEvent(mouseEvent,false);
    this->bpEnd = mouseEvent->pos();

    if (this->actionEvent.getType() == GLActionEvent::Translate)
    {
        this->showRotationSphere = true;
        this->dtx =   2 * (this->bpEnd.x() - this->bpStart.x()) / float(this->width());
        this->dty = - 2 * (this->bpEnd.y() - this->bpStart.y()) / float(this->width());
        this->dtz = 0.0;
    }
    else if (this->actionEvent.getType() == GLActionEvent::TranslateZ)
    {
        this->showRotationSphere = true;
        this->dtx = 0.0;
        this->dty = 0.0;
        this->dtz = this->scale * 2 * (this->bpEnd.y() - this->bpStart.y()) / float(this->width());
    }
    else if (this->actionEvent.getType() == GLActionEvent::Rotate)
    {
        this->showRotationSphere = true;
        this->drx = 500 * (this->bpEnd.y() - this->bpStart.y()) / float(this->width());
        this->dry = 500 * (this->bpEnd.x() - this->bpStart.x()) / float(this->width());
    }
    else if (this->actionEvent.getType() == GLActionEvent::Zoom)
    {
        this->showRotationSphere = true;
        this->dscale = (this->bpEnd.y() - this->bpStart.y()) / float(this->width());
    }
    this->bpStart = this->bpEnd;

    this->processActionEvent();
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::enterEvent(QEnterEvent *)
{
    R_LOG_TRACE_IN;
    this->setFocus();
    R_LOG_TRACE_OUT;
}

void GLWidget::leaveEvent(QEvent *)
{
    R_LOG_TRACE;
}

void GLWidget::wheelEvent(QWheelEvent *mouseEvent)
{
    R_LOG_TRACE_IN;
    this->actionEvent.setScrollPhase(Qt::ScrollUpdate);

    QPoint numPixels = mouseEvent->pixelDelta();
    QPoint numDegrees = mouseEvent->angleDelta();
    QPoint numSteps;
    float scaleFactor = 8.0f;

    if (!numPixels.isNull())
    {
        numSteps = numPixels;
    }
    else if (!numDegrees.isNull())
    {
        numSteps = numDegrees / 15;
    }

    float x = float(mouseEvent->position().x());
    float y = float(mouseEvent->position().y());
    float w = float(this->width());
    float h = float(this->height());

    if (this->actionEvent.getType() == GLActionEvent::TranslateZ)
    {
        this->showRotationSphere = true;
        this->dtx = 0.0;
        this->dty = 0.0;
        this->dtz = this->scale*float(numSteps.y())/(100.0f*scaleFactor);
    }
    else if (this->actionEvent.getType() == GLActionEvent::Zoom)
    {
        // Shift while scrolling zooms in coarse steps for crossing a large
        // range of scales quickly.
        const float zoomSpeed = (mouseEvent->modifiers() & Qt::ShiftModifier) ? 10.0f : 1.0f;

        this->dtx = 2.0f*x/w - 1.0f;
        this->dty = 2.0f*y/h - 1.0f;
        this->dty = (0.5f - y/h)*2.0f*h/w;
        // A step of one or more collapses or mirrors the scene, which the fast
        // zoom can reach on a single flick of a pixel-delta wheel, so the step
        // is held short of it.
        float zoomScale = qBound(-0.9f,zoomSpeed*float(numSteps.y())/float(this->height()),0.9f);
        this->dtx *= zoomScale;
        this->dty *= zoomScale;
        this->dscale = -zoomScale;
    }

    this->actionEvent.setScrollPhase(Qt::NoScrollPhase);

    this->processActionEvent();
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::keyPressEvent(QKeyEvent *keyEvent)
{
    R_LOG_TRACE_IN;
    this->actionEvent.setKeyEvent(keyEvent,false);
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::keyReleaseEvent(QKeyEvent *keyEvent)
{
    R_LOG_TRACE_IN;
    this->actionEvent.setKeyEvent(keyEvent,true);
    this->showRotationSphere = false;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::calculateModelScale()
{
    R_LOG_TRACE_IN;
    this->mscale = float(Application::instance()->getSession()->getModel(this->getModelID()).findNodeScale());
    if (this->mscale < float(RConstants::eps))
    {
        this->mscale = float(RConstants::eps);
    }
    R_LOG_TRACE_OUT;
}

void GLWidget::calculatePickRay(const QPoint &screenPosition, double viewDepth, RR3Vector &position, RR3Vector &direction, bool applyModelScale) const
{
    R_LOG_TRACE_IN;
    double wx = 1.0;
    double wy = double(this->height()) / double(this->width());
    double x = 2.0*wx*(double(screenPosition.x()) / double(this->width())) - wx;
    double y = 2.0*wy*(1.0 - double(screenPosition.y()) / double(this->height())) - wy;
    double vd = viewDepth;

    RRMatrix R(4,4);
    for (uint i=0;i<4;i++)
    {
        for (uint j=0;j<4;j++)
        {
            R[i][j] = this->gMatrix[4*j+i] * (applyModelScale ? double(this->mscale) : 1.0);
        }
    }
    R.invert();

    RRVector v1(4),v2(4);

    v1[0] = x;
    v1[1] = y;
    v1[2] = vd;
    v1[3] = 1.0;

    RRMatrix::mlt(R,v1,v2);

    position[0] = v2[0];
    position[1] = v2[1];
    position[2] = v2[2];

    v1[0] = x;
    v1[1] = y;
    v1[2] = 0.0;
    v1[3] = 1.0;

    RRMatrix::mlt(R,v1,v2);

    direction[0] = v2[0]-position[0];
    direction[1] = v2[1]-position[1];
    direction[2] = v2[2]-position[2];
    direction.normalize();
    R_LOG_TRACE_OUT;
}

void GLWidget::convertModelToScreen(const RR3Vector &realPosition, QPoint &screenPosition) const
{
    R_LOG_TRACE_IN;
    RRMatrix R(4,4);
    for (uint i=0;i<4;i++)
    {
        for (uint j=0;j<4;j++)
        {
            R[i][j] = this->gMatrix[4*j+i] * double(this->mscale);
        }
    }

    RRVector v1(4),v2(4);

    v1[0] = realPosition[0];
    v1[1] = realPosition[1];
    v1[2] = realPosition[2];
    v1[3] = 1.0 / double(this->mscale);

    RRMatrix::mlt(R,v1,v2);

    double wx = 1.0;
    double wy = double(this->height()) / double(this->width());

    double x = double(this->width()) * (v2[0] + wx)/(2.0*wx);
    double y = double(this->height()) * (1.0 - (v2[1] + wy)/(2.0*wy));

    screenPosition.setX(qRound(x));
    screenPosition.setY(qRound(y));
    R_LOG_TRACE_OUT;
}

void GLWidget::convertScreenToModel(const QPoint &screenPosition, RR3Vector &modelPosition)
{
    R_LOG_TRACE_IN;
    double wx = 1.0;
    double wy = double(this->height()) / double(this->width());
    double x = 2.0*wx*(double(screenPosition.x()) / double(this->width())) - wx;
    double y = 2.0*wy*(1.0 - double(screenPosition.y()) / double(this->height())) - wy;

    RRMatrix R(4,4);
    for (uint i=0;i<4;i++)
    {
        for (uint j=0;j<4;j++)
        {
            R[i][j] = this->gMatrix[4*j+i] * double(this->mscale);
        }
    }
    R.invert();

    RRVector v1(4),v2(4);

    v1[0] = x;
    v1[1] = y;
    v1[2] = 0.0;
    v1[3] = 1.0;

    RRMatrix::mlt(R,v1,v2);

    modelPosition[0] = v2[0];
    modelPosition[1] = v2[1];
    modelPosition[2] = v2[2];
    R_LOG_TRACE_OUT;
}

double GLWidget::calculateViewDepth() const
{
    R_LOG_TRACE;
    return 1000.0 * double(this->scale);
}

void GLWidget::collectLights(std::vector<QVector4D> &positions,
                             std::vector<QVector4D> &ambients,
                             std::vector<QVector4D> &diffuses) const
{
    R_LOG_TRACE_IN;
    positions.clear();
    ambients.clear();
    diffuses.clear();

    // Only enabled lights are collected, which matches the glEnable(GL_LIGHTi)
    // behaviour of the fixed-function pipeline.  Positions are eye space: the
    // original glLightfv() calls were made while the model-view was identity.
    for (uint i = 0; i < this->displayProperties.getNLights(); i++)
    {
        const RGLLight &light = this->displayProperties.getLight(i);
        if (!light.getEnabled())
        {
            continue;
        }
        if (positions.size() >= 8)
        {
            break;
        }

        const RR3Vector &position = light.getPosition();
        positions.push_back(QVector4D(float(position[0]), float(position[1]), float(position[2]), 0.0f));

        const QColor &ambient = light.getAmbient();
        ambients.push_back(QVector4D(float(ambient.redF()), float(ambient.greenF()),
                                     float(ambient.blueF()), float(ambient.alphaF())));

        const QColor &diffuse = light.getDiffuse();
        diffuses.push_back(QVector4D(float(diffuse.redF()), float(diffuse.greenF()),
                                     float(diffuse.blueF()), float(diffuse.alphaF())));
    }
    R_LOG_TRACE_OUT;
}

void GLWidget::showLight(const RGLLight &rGlLight)
{
    R_LOG_TRACE_IN;
    GLenum lightNumber = GL_LIGHT0;

    switch (rGlLight.getLightNumber())
    {
        case 0:
        {
            lightNumber = GL_LIGHT0;
            break;
        }
        case 1:
        {
            lightNumber = GL_LIGHT1;
            break;
        }
        case 2:
        {
            lightNumber = GL_LIGHT2;
            break;
        }
        case 3:
        {
            lightNumber = GL_LIGHT3;
            break;
        }
        case 4:
        {
            lightNumber = GL_LIGHT4;
            break;
        }
        case 5:
        {
            lightNumber = GL_LIGHT5;
            break;
        }
        case 6:
        {
            lightNumber = GL_LIGHT6;
            break;
        }
        case 7:
        {
            lightNumber = GL_LIGHT7;
            break;
        }
        default:
        {
            lightNumber = GL_LIGHT0;
            break;
        }
    }

    if (!rGlLight.getEnabled())
    {
        GL_SAFE_CALL(glDisable(lightNumber));
        R_LOG_TRACE_OUT;
        return;
    }

    GLfloat lightKa[4];
    GLfloat lightKs[4];
    GLfloat lightKd[4];
    GLfloat lightDr[3];
    GLfloat lightPs[4];

    lightKa[0] = GLfloat(rGlLight.getAmbient().redF());
    lightKa[1] = GLfloat(rGlLight.getAmbient().greenF());
    lightKa[2] = GLfloat(rGlLight.getAmbient().blueF());
    lightKa[3] = GLfloat(rGlLight.getAmbient().alphaF());

    lightKs[0] = GLfloat(rGlLight.getSpecular().redF());
    lightKs[1] = GLfloat(rGlLight.getSpecular().greenF());
    lightKs[2] = GLfloat(rGlLight.getSpecular().blueF());
    lightKs[3] = GLfloat(rGlLight.getSpecular().alphaF());

    lightKd[0] = GLfloat(rGlLight.getDiffuse().redF());
    lightKd[1] = GLfloat(rGlLight.getDiffuse().greenF());
    lightKd[2] = GLfloat(rGlLight.getDiffuse().blueF());
    lightKd[3] = GLfloat(rGlLight.getDiffuse().alphaF());

    lightDr[0] = GLfloat(rGlLight.getDirection()[0]);
    lightDr[1] = GLfloat(rGlLight.getDirection()[1]);
    lightDr[2] = GLfloat(rGlLight.getDirection()[2]);

    lightPs[0] = GLfloat(rGlLight.getPosition()[0]);
    lightPs[1] = GLfloat(rGlLight.getPosition()[1]);
    lightPs[2] = GLfloat(rGlLight.getPosition()[2]);
    lightPs[3] = 0.0;

    GL_SAFE_CALL(glEnable(lightNumber));

    GL_SAFE_CALL(glLightfv(lightNumber,GL_AMBIENT,lightKa));
    GL_SAFE_CALL(glLightfv(lightNumber,GL_SPECULAR,lightKs));
    GL_SAFE_CALL(glLightfv(lightNumber,GL_DIFFUSE,lightKd));
    GL_SAFE_CALL(glLightfv(lightNumber,GL_SPOT_DIRECTION,lightDr));
    GL_SAFE_CALL(glLightfv(lightNumber,GL_POSITION,lightPs));
    R_LOG_TRACE_OUT;
}

GLint GLWidget::project(GLdouble objx, GLdouble objy, GLdouble objz,
                        const GLdouble model[16], const GLdouble proj[16],
                        const GLint viewport[4],
                        GLdouble *winx, GLdouble *winy, GLdouble *winz)
{
    R_LOG_TRACE_IN;
    GLdouble in[4], out[4];

    in[0] = objx;
    in[1] = objy;
    in[2] = objz;
    in[3] = 1.0;

    this->transformPoint(out, model, in);
    this->transformPoint(in, proj, out);

    if (in[3] == 0.0)
    {
        R_LOG_TRACE_OUT;
        return GL_FALSE;
    }

    in[0] /= in[3];
    in[1] /= in[3];
    in[2] /= in[3];

    *winx = viewport[0] / this->desktopDevicePixelRatio + (1 + in[0]) * (viewport[2] / this->desktopDevicePixelRatio) / 2;
    *winy = viewport[1] / this->desktopDevicePixelRatio + (1 + in[1]) * (viewport[3] / this->desktopDevicePixelRatio) / 2;

    *winz = (1 + in[2]) / 2;
    R_LOG_TRACE_OUT;
    return GL_TRUE;
}

void GLWidget::transformPoint(GLdouble out[4], const GLdouble m[16], const GLdouble in[4])
{
    R_LOG_TRACE_IN;
    #define M(row,col)  m[col*4+row]
    out[0] = M(0, 0) * in[0] + M(0, 1) * in[1] + M(0, 2) * in[2] + M(0, 3) * in[3];
    out[1] = M(1, 0) * in[0] + M(1, 1) * in[1] + M(1, 2) * in[2] + M(1, 3) * in[3];
    out[2] = M(2, 0) * in[0] + M(2, 1) * in[1] + M(2, 2) * in[2] + M(2, 3) * in[3];
    out[3] = M(3, 0) * in[0] + M(3, 1) * in[1] + M(3, 2) * in[2] + M(3, 3) * in[3];
    #undef M
    R_LOG_TRACE_OUT;
}

void GLWidget::resetView(float xRotation, float yRotation, float zRotation)
{
    R_LOG_TRACE_IN;
    this->scale = 1.0;

    this->calculateModelScale();

    double xPosition(0.0), yPosition(0.0), zPosition(0.0);

    Application::instance()->getSession()->getModel(this->getModelID()).findNodeCenter(xPosition,yPosition,zPosition);

    xPosition *= double(this->mscale);
    yPosition *= double(this->mscale);
    zPosition *= double(this->mscale);

    // Build the initial view matrix entirely on the CPU — no GL readback needed.
    QMatrix4x4 m;
    m.rotate(xRotation, 1.0f, 0.0f, 0.0f);
    m.rotate(yRotation, 0.0f, 1.0f, 0.0f);
    m.rotate(zRotation, 0.0f, 0.0f, 1.0f);

    // lMatrix = rotation only (used for the local-axis indicator).
    matrixToGL(m, this->lMatrix);

    m.translate(float(-xPosition), float(-yPosition), float(-zPosition));

    // gMatrix = rotation + translation (used for the main scene).
    matrixToGL(m, this->gMatrix);

    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::setClippingPlane(bool enabled, double distance)
{
    R_LOG_TRACE_IN;
    this->clippingPlaneEnabled = enabled;
    this->clippingPlaneDistance = distance;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onEntityVisibilityChanged(uint, REntityGroupType, uint, bool )
{
    R_LOG_TRACE_IN;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onDisplayPropertiesChanged(uint modelID, REntityGroupType elementGrpType, uint entityID)
{
    R_LOG_TRACE_IN;

    if (this->modelID != modelID)
    {
        R_LOG_TRACE_OUT;
        return;
    }

    switch (elementGrpType)
    {
        case R_ENTITY_GROUP_POINT:
            if (this->glModelList.getNGlPointLists() > entityID)
            {
                this->glModelList.getGlPointList(entityID).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
            break;
        case R_ENTITY_GROUP_LINE:
            if (this->glModelList.getNGlLineLists() > entityID)
            {
                this->glModelList.getGlLineList(entityID).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
            break;
        case R_ENTITY_GROUP_SURFACE:
            if (this->glModelList.getNGlSurfaceLists() > entityID)
            {
                this->glModelList.getGlSurfaceList(entityID).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
            break;
        case R_ENTITY_GROUP_VOLUME:
            if (this->glModelList.getNGlVolumeLists() > entityID)
            {
                this->glModelList.getGlVolumeList(entityID).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
            break;
        case R_ENTITY_GROUP_VECTOR_FIELD:
            if (this->glModelList.getNGlVectorFieldLists() > entityID)
            {
                this->glModelList.getGlVectorFieldList(entityID).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
            break;
        case R_ENTITY_GROUP_SCALAR_FIELD:
            if (this->glModelList.getNGlScalarFieldLists() > entityID)
            {
                this->glModelList.getGlScalarFieldList(entityID).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
            break;
        case R_ENTITY_GROUP_STREAM_LINE:
            if (this->glModelList.getNGlStreamLineLists() > entityID)
            {
                this->glModelList.getGlStreamLineList(entityID).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
            break;
        case R_ENTITY_GROUP_CUT:
            if (this->glModelList.getNGlCutLists() > entityID)
            {
                this->glModelList.getGlCutList(entityID).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
            break;
        case R_ENTITY_GROUP_ISO:
            if (this->glModelList.getNGlIsoLists() > entityID)
            {
                this->glModelList.getGlIsoList(entityID).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
            }
            break;
        default:
            break;
    }

    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onVariableDataChanged(uint modelID, RVariableType variableType)
{
    R_LOG_TRACE_IN;

    if (this->modelID != modelID)
    {
        R_LOG_TRACE_OUT;
        return;
    }

    Model &rModel = Application::instance()->getSession()->getModel(this->modelID);

    try
    {

        if (this->glModelList.getNGlPointLists() > 0)
        {
            for (uint j=0;j<rModel.getNPoints();j++)
            {
                const std::map<RVariableType,REntityGroupVariableDisplayTypeMask> &egVarData = rModel.getPoint(j).getData().getVariableData();
                if (egVarData.find(variableType) != egVarData.end())
                {
                    this->glModelList.getGlPointList(j).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
            }
        }

        if (this->glModelList.getNGlLineLists() > 0)
        {
            for (uint j=0;j<rModel.getNLines();j++)
            {
                const std::map<RVariableType,REntityGroupVariableDisplayTypeMask> &egVarData = rModel.getLine(j).getData().getVariableData();
                if (egVarData.find(variableType) != egVarData.end())
                {
                    this->glModelList.getGlLineList(j).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
            }
        }

        if (this->glModelList.getNGlSurfaceLists() > 0)
        {
            for (uint j=0;j<rModel.getNSurfaces();j++)
            {
                const std::map<RVariableType,REntityGroupVariableDisplayTypeMask> &egVarData = rModel.getSurface(j).getData().getVariableData();
                if (egVarData.find(variableType) != egVarData.end())
                {
                    this->glModelList.getGlSurfaceList(j).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
            }
        }

        if (this->glModelList.getNGlVolumeLists() > 0)
        {
            for (uint j=0;j<rModel.getNVolumes();j++)
            {
                const std::map<RVariableType,REntityGroupVariableDisplayTypeMask> &egVarData = rModel.getVolume(j).getData().getVariableData();
                if (egVarData.find(variableType) != egVarData.end())
                {
                    this->glModelList.getGlVolumeList(j).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
            }
        }

        if (this->glModelList.getNGlVectorFieldLists() > 0)
        {
            for (uint j=0;j<rModel.getNVectorFields();j++)
            {
                const std::map<RVariableType,REntityGroupVariableDisplayTypeMask> &egVarData = rModel.getVectorField(j).getData().getVariableData();
                if (egVarData.find(variableType) != egVarData.end() || rModel.getVectorField(j).getVariableType() == variableType)
                {
                    this->glModelList.getGlVectorFieldList(j).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
            }
        }

        if (this->glModelList.getNGlScalarFieldLists() > 0)
        {
            for (uint j=0;j<rModel.getNScalarFields();j++)
            {
                const std::map<RVariableType,REntityGroupVariableDisplayTypeMask> &egVarData = rModel.getScalarField(j).getData().getVariableData();
                if (egVarData.find(variableType) != egVarData.end() || rModel.getScalarField(j).getVariableType() == variableType)
                {
                    this->glModelList.getGlScalarFieldList(j).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
            }
        }

        if (this->glModelList.getNGlStreamLineLists() > 0)
        {
            for (uint j=0;j<rModel.getNStreamLines();j++)
            {
                const std::map<RVariableType,REntityGroupVariableDisplayTypeMask> &egVarData = rModel.getStreamLine(j).getData().getVariableData();
                if (egVarData.find(variableType) != egVarData.end() || rModel.getStreamLine(j).getVariableType() == variableType)
                {
                    this->glModelList.getGlStreamLineList(j).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
            }
        }

        if (this->glModelList.getNGlCutLists() > 0)
        {
            for (uint j=0;j<rModel.getNCuts();j++)
            {
                const std::map<RVariableType,REntityGroupVariableDisplayTypeMask> &egVarData = rModel.getCut(j).getData().getVariableData();
                if (egVarData.find(variableType) != egVarData.end())
                {
                    this->glModelList.getGlCutList(j).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
            }
        }

        if (this->glModelList.getNGlIsoLists() > 0)
        {
            for (uint j=0;j<rModel.getNIsos();j++)
            {
                const std::map<RVariableType,REntityGroupVariableDisplayTypeMask> &egVarData = rModel.getIso(j).getData().getVariableData();
                if (egVarData.find(variableType) != egVarData.end() || rModel.getIso(j).getVariableType() == variableType)
                {
                    this->glModelList.getGlIsoList(j).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
            }
        }
    }
    catch (const RError &rError)
    {
        RLogger::error("Failed to handle event. %s",rError.getMessage().toUtf8().constData());
    }

    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onVariableDataChanged(const SessionEntityID &entityID, RVariableType)
{
    R_LOG_TRACE_IN;

    if (this->modelID != entityID.getMid())
    {
        R_LOG_TRACE_OUT;
        return;
    }

    try
    {
        switch (entityID.getType())
        {
            case R_ENTITY_GROUP_POINT:
                if (this->glModelList.getNGlPointLists() > entityID.getEid())
                {
                    this->glModelList.getGlPointList(entityID.getEid()).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
                break;
            case R_ENTITY_GROUP_LINE:
                if (this->glModelList.getNGlLineLists() > entityID.getEid())
                {
                    this->glModelList.getGlLineList(entityID.getEid()).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
                break;
            case R_ENTITY_GROUP_SURFACE:
                if (this->glModelList.getNGlSurfaceLists() > entityID.getEid())
                {
                    this->glModelList.getGlSurfaceList(entityID.getEid()).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
                break;
            case R_ENTITY_GROUP_VOLUME:
                if (this->glModelList.getNGlVolumeLists() > entityID.getEid())
                {
                    this->glModelList.getGlVolumeList(entityID.getEid()).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
                break;
            case R_ENTITY_GROUP_VECTOR_FIELD:
                if (this->glModelList.getNGlVectorFieldLists() > entityID.getEid())
                {
                    this->glModelList.getGlVectorFieldList(entityID.getEid()).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
                break;
            case R_ENTITY_GROUP_SCALAR_FIELD:
                if (this->glModelList.getNGlScalarFieldLists() > entityID.getEid())
                {
                    this->glModelList.getGlScalarFieldList(entityID.getEid()).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
                break;
            case R_ENTITY_GROUP_STREAM_LINE:
                if (this->glModelList.getNGlStreamLineLists() > entityID.getEid())
                {
                    this->glModelList.getGlStreamLineList(entityID.getEid()).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
                break;
            case R_ENTITY_GROUP_CUT:
                if (this->glModelList.getNGlCutLists() > entityID.getEid())
                {
                    this->glModelList.getGlCutList(entityID.getEid()).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
                break;
            case R_ENTITY_GROUP_ISO:
                if (this->glModelList.getNGlIsoLists() > entityID.getEid())
                {
                    this->glModelList.getGlIsoList(entityID.getEid()).setListInvalid(GL_ENTITY_LIST_ITEM_NORMAL);
                }
                break;
            default:
                break;
        }
    }
    catch (const RError &rError)
    {
        RLogger::error("Failed to handle event. %s",rError.getMessage().toUtf8().constData());
    }

    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onModelChanged(uint modelID)
{
    R_LOG_TRACE_IN;
    if (this->modelID != modelID)
    {
        R_LOG_TRACE_OUT;
        return;
    }
    this->calculateModelScale();
    this->glModelList.clear();
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onModelSelectionChanged(uint modelID)
{
    R_LOG_TRACE_IN;
    // Selected entities are drawn highlighted, which is a shader state rather
    // than part of the recorded geometry - a repaint is all it takes.
    if (this->modelID == modelID)
    {
        this->update();
    }
    R_LOG_TRACE_OUT;
}

void GLWidget::onResultsChanged(uint modelID)
{
    R_LOG_TRACE_IN;
    if (this->modelID != modelID)
    {
        R_LOG_TRACE_OUT;
        return;
    }
    this->glModelList.invalidateAll();
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onProblemChanged(uint modelID)
{
    R_LOG_TRACE_IN;
    if (this->modelID != modelID)
    {
        R_LOG_TRACE_OUT;
        return;
    }
    // Boundary condition symbols are drawn outside of the recorded entity lists,
    // so a repaint is enough to show the changed conditions.
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onBeginDrawStreamLinePosition(const RR3Vector &streamLinePosition)
{
    R_LOG_TRACE_IN;
    this->drawStreamLinePosition = true;
    this->streamLinePosition = streamLinePosition;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onEndDrawStreamLinePosition()
{
    R_LOG_TRACE_IN;
    this->drawStreamLinePosition = false;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onBeginDrawScaleOrigin(const RR3Vector &scaleOrigin)
{
    R_LOG_TRACE_IN;
    this->drawScaleOrigin = true;
    this->scaleOrigin = scaleOrigin;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onEndDrawScaleOrigin()
{
    R_LOG_TRACE_IN;
    this->drawScaleOrigin = false;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onBeginDrawRotationOrigin(const RR3Vector &rotationOrigin)
{
    R_LOG_TRACE_IN;
    this->drawRotationOrigin = true;
    this->rotationOrigin = rotationOrigin;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onEndDrawRotationOrigin()
{
    R_LOG_TRACE_IN;
    this->drawRotationOrigin = false;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onBeginDrawLocalDirections(const QList<RLocalDirection> &localDirections)
{
    R_LOG_TRACE_IN;
    this->drawLocalDirections = true;
    this->localDirections = localDirections;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onEndDrawLocalDirections()
{
    R_LOG_TRACE_IN;
    this->drawLocalDirections = false;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onBeginDrawCutPlane(const RPlane &plane)
{
    R_LOG_TRACE_IN;
    this->drawCutPlane = true;
    this->cutPlane = plane;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onEndDrawCutPlane()
{
    this->drawCutPlane = false;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onBeginDrawMoveNodes(const QMap<SessionNodeID, RR3Vector> &nodesToMove)
{
    R_LOG_TRACE_IN;
    this->nodesToMove = nodesToMove;
    this->drawMoveNodes = true;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onEndDrawMoveNodes()
{
    R_LOG_TRACE_IN;
    this->drawMoveNodes = false;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onDrawObjectAdded()
{
    R_LOG_TRACE_IN;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onDrawObjectRemoved()
{
    R_LOG_TRACE_IN;
    this->update();
    R_LOG_TRACE_OUT;
}

void GLWidget::onDrawObjectChanged(uint)
{
    R_LOG_TRACE_IN;
    this->update();
    R_LOG_TRACE_OUT;
}

const GLModelList &GLWidget::getGLModelList() const
{
    R_LOG_TRACE;
    return this->useGlVoidModelList ? this->glVoidModelList : this->glModelList;
}

GLModelList &GLWidget::getGLModelList()
{
    R_LOG_TRACE;
    return this->useGlVoidModelList ? this->glVoidModelList : this->glModelList;
}

const GLActionEvent &GLWidget::getGLActionEvent() const
{
    R_LOG_TRACE;
    return this->actionEvent;
}

const GLDisplayProperties &GLWidget::getGLDisplayProperties() const
{
    R_LOG_TRACE;
    return this->displayProperties;
}

GLDisplayProperties &GLWidget::getGLDisplayProperties()
{
    R_LOG_TRACE;
    return this->displayProperties;
}

bool GLWidget::getUseGLVoidModelList() const
{
    R_LOG_TRACE;
    return this->useGlVoidModelList;
}

void GLWidget::setUseGLVoidModelList(bool useGlVoidModelList)
{
    R_LOG_TRACE_IN;
    this->useGlVoidModelList = useGlVoidModelList;
    R_LOG_TRACE_OUT;
}

bool GLWidget::getTwoSidedFace() const
{
    R_LOG_TRACE;
    return this->twoSidedFace;
}

void GLWidget::setTwoSidedFace(bool twoSidedFace)
{
    R_LOG_TRACE_IN;
    if (this->twoSidedFace != twoSidedFace)
    {
        this->twoSidedFace = twoSidedFace;
        Application::instance()->getSession()->setModelChanged(this->modelID);
    }
    R_LOG_TRACE_OUT;
}

bool GLWidget::getHighlightSelected() const
{
    R_LOG_TRACE;
    return this->highlightSelected;
}

void GLWidget::setHighlightSelected(bool highlightSelected)
{
    R_LOG_TRACE_IN;
    // Highlight is a shader state rather than part of the recorded geometry - a repaint is all it takes.
    if (this->highlightSelected != highlightSelected)
    {
        this->highlightSelected = highlightSelected;
        this->update();
    }
    R_LOG_TRACE_OUT;
}

void GLWidget::takeScreenShot(const QString &fileName)
{
    R_LOG_TRACE_IN;
    // Screenshots requested by the application (reports, animations) keep everything.
    ScreenShotOptions options;
    if (fileName.isEmpty())
    {
        ScreenShotOptionsDialog optionsDialog(this->screenShotOptions,Application::instance()->getMainWindow());
        if (optionsDialog.exec() != QDialog::Accepted)
        {
            R_LOG_TRACE_OUT;
            return;
        }
        options = this->screenShotOptions = optionsDialog.getOptions();
    }

    QImage image(this->grabScreenShotImage(options));

    // Grabbed image does not contain the overlay.
    image.setDevicePixelRatio(double(image.width())/double(this->width()));
    {
        QPainter screenShotPainter(&image);
        this->paintOverlay(screenShotPainter,options);
    }
    if (options.removeBackground && options.cropToContent)
    {
        image = GLWidget::cropTransparentArea(image);
    }
    QPixmap screenShot(QPixmap::fromImage(image));

    QString format = "PNG";
    QString saveFileName(fileName);

    QList<QString> supportedFormats = ApplicationSettings::getSupportedImageFormats();

    if (saveFileName.isEmpty())
    {
        QString filter;

        if (supportedFormats.size() > 0)
        {
            filter = tr("Image files") + QString(" (");

            for (int i=0;i<supportedFormats.size();i++)
            {
                filter += QString("*.%1 ").arg(supportedFormats[i].toLower());
            }

            filter += QString(");;");

            for (int i=0;i<supportedFormats.size();i++)
            {
                filter += QString("%1 (*.%2);;").arg(supportedFormats[i].toUpper(),supportedFormats[i].toLower());
            }
        }
        filter += "All Files (*)";

        saveFileName = QFileDialog::getSaveFileName(Application::instance()->getMainWindow(),
                                                    tr("Save screenshot as"),
                                                    Application::instance()->getSession()->getModel(this->modelID).buildScreenShotFileName(format.toLower()),
                                                    filter);
    }

    if (!saveFileName.isEmpty())
    {
        QFileInfo fi(saveFileName);
        QString suffix(fi.suffix().toUpper());

        for (int i=0;i<supportedFormats.size();i++)
        {
            if (suffix == supportedFormats[i].toUpper())
            {
                format = suffix;
            }
        }

        RLogger::info("Saving screen-shot file \'%s\' in format \'%s\'.\n",saveFileName.toUtf8().constData(), format.toUtf8().constData());
        screenShot.save(saveFileName, format.toUtf8().constData());
    }
    R_LOG_TRACE_OUT;
}

QImage GLWidget::grabScreenShotImage(const ScreenShotOptions &options)
{
    R_LOG_TRACE_IN;
    // Grabbing the frame buffer renders a fresh frame with the flags below.
    this->screenShotHideGlobalAxis = options.removeGlobalAxis;
    this->screenShotHideModelDimensions = options.removeModelDimensions;

    QImage image;
    if (!options.removeBackground)
    {
        image = this->renderSurface->grabImage().convertToFormat(QImage::Format_ARGB32_Premultiplied);
    }
    else
    {
        // The frame buffer may not carry an alpha channel, so transparency is recovered
        // from two renders over black and over white: the brighter the white render is
        // compared to the black one, the more of the background shows through.
        this->screenShotBgColor = QColor(0,0,0);
        const QImage blackImage(this->renderSurface->grabImage().convertToFormat(QImage::Format_ARGB32));
        this->screenShotBgColor = QColor(255,255,255);
        const QImage whiteImage(this->renderSurface->grabImage().convertToFormat(QImage::Format_ARGB32));
        this->screenShotBgColor = QColor();

        if (blackImage.size() == whiteImage.size())
        {
            image = QImage(blackImage.size(),QImage::Format_ARGB32_Premultiplied);
            for (int y=0;y<image.height();y++)
            {
                const QRgb *blackLine = reinterpret_cast<const QRgb*>(blackImage.constScanLine(y));
                const QRgb *whiteLine = reinterpret_cast<const QRgb*>(whiteImage.constScanLine(y));
                QRgb *imageLine = reinterpret_cast<QRgb*>(image.scanLine(y));
                for (int x=0;x<image.width();x++)
                {
                    const QRgb b = blackLine[x];
                    const QRgb w = whiteLine[x];
                    const int diff = (qRed(w) - qRed(b)) + (qGreen(w) - qGreen(b)) + (qBlue(w) - qBlue(b));
                    const int alpha = std::clamp(255 - (diff + 1)/3,0,255);
                    // Render over black is the colour already multiplied by alpha.
                    imageLine[x] = qRgba(std::min(qRed(b),alpha),
                                         std::min(qGreen(b),alpha),
                                         std::min(qBlue(b),alpha),
                                         alpha);
                }
            }
        }
        else
        {
            image = blackImage.convertToFormat(QImage::Format_ARGB32_Premultiplied);
        }
    }

    this->screenShotHideGlobalAxis = false;
    this->screenShotHideModelDimensions = false;
    this->screenShotBgColor = QColor();

    // Bring the view back to its regular look.
    this->update();

    R_LOG_TRACE_OUT;
    return image;
}

QImage GLWidget::cropTransparentArea(const QImage &image)
{
    R_LOG_TRACE_IN;
    const QImage argbImage(image.convertToFormat(QImage::Format_ARGB32_Premultiplied));

    int left = argbImage.width();
    int right = -1;
    int top = argbImage.height();
    int bottom = -1;

    for (int y=0;y<argbImage.height();y++)
    {
        const QRgb *line = reinterpret_cast<const QRgb*>(argbImage.constScanLine(y));
        for (int x=0;x<argbImage.width();x++)
        {
            if (qAlpha(line[x]) > 0)
            {
                left = std::min(left,x);
                right = std::max(right,x);
                top = std::min(top,y);
                bottom = std::max(bottom,y);
            }
        }
    }

    if (right < 0)
    {
        // Nothing but transparent background - keep the image as it is.
        R_LOG_TRACE_OUT;
        return image;
    }

    QImage croppedImage(argbImage.copy(QRect(QPoint(left,top),QPoint(right,bottom))));
    croppedImage.setDevicePixelRatio(image.devicePixelRatio());
    R_LOG_TRACE_OUT;
    return croppedImage;
}

GLShaderProgram &GLWidget::getMainShaderProgram()
{
    return this->mainShaderProgram;
}

void GLWidget::qglColor(const QColor &color)
{
    R_LOG_TRACE_IN;
    this->currentGLColor = color;
    // Route through GLFunctions so the colour is captured during VBO recording.
    GLFunctions::color4ub(GLubyte(color.red()), GLubyte(color.green()), GLubyte(color.blue()), GLubyte(color.alpha()));
    R_LOG_TRACE_OUT;
}

void GLWidget::qglClearColor(const QColor &clearColor)
{
    R_LOG_TRACE_IN;
    this->clearColor = clearColor;
    if (RenderBackend::isOpenGL())
    {
        GL_SAFE_CALL(glClearColor(GLclampf(clearColor.redF()),
                                  GLclampf(clearColor.greenF()),
                                  GLclampf(clearColor.blueF()),
                                  GLclampf(clearColor.alphaF())));
    }
    R_LOG_TRACE_OUT;
}

void GLWidget::renderText(double x, double y, double z, const QString &str, const QFont &font)
{
    R_LOG_TRACE_IN;
    // Project the 3D point to 2D screen coordinates.
    // We still need the current modelview (it changes per-draw-call for mscale etc.),
    // but we use the cached projMatrix to avoid that readback.
    int height = this->height();
    GLdouble model[16];
    int viewport[4];
    GLint view[4];
    RenderMatrixStack::getModelViewGL(model);
    RenderMatrixStack::getViewport(viewport);
    for (int i = 0; i < 4; i++)
    {
        view[i] = GLint(viewport[i]);
    }
    GLdouble textPosX = 0, textPosY = 0, textPosZ = 0;
    this->project(x, y, z,
                  model, this->projMatrix, &view[0],
                  &textPosX, &textPosY, &textPosZ);
    textPosY = height - textPosY; // y is inverted

    // Use the cached draw color instead of glGetDoublev(GL_CURRENT_COLOR).
    QColor fontColor = this->currentGLColor;

    this->glTextRenderer.add(GLTextRendererItem(fontColor,font,QPointF(textPosX, textPosY)," " + str));
    R_LOG_TRACE_OUT;
}
