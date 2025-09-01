#include "modules/designer/HMIDesigner.h"
#include "modules/designer/ToolboxWidget.h"
#include "modules/designer/DesignerGraphicsView.h"
#include "modules/designer/DevicePropertiesPanel.h"
#include "modules/designer/commands/Commands.h"
#include "modules/designer/toolbox/ToolboxManager.h"
#include "core/ProjectManager.h"
#include "core/ProjectFile.h"
#include "ui/NewProjectWizard.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QClipboard>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QUndoStack>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QTranslator>
#include <QFile>
#include <QActionGroup>
#include <QInputDialog>
#include <QLabel>

HMIDesigner::HMIDesigner(QWidget *parent)
    : QWidget(parent), m_mainWindow(nullptr), m_scene(new QGraphicsScene(this)), m_view(new DesignerGraphicsView(m_scene, this)), m_projectModified(false), m_canvasSize(1920, 1080), m_gridSize(10), m_snapToGrid(true), m_showGrid(true), m_coordinatesLabel(nullptr), m_selectionInfoLabel(nullptr), m_projectManager(new ProjectManager(this)), m_currentProject(nullptr), m_toolboxDock(nullptr), m_propertyDock(nullptr), m_layerDock(nullptr), m_dataPointDock(nullptr), m_projectTreeDock(nullptr), m_toolbox(nullptr), m_propertyBrowser(nullptr), m_layerPanel(nullptr), m_dataPointPanel(nullptr), m_projectTreePanel(nullptr), m_toolboxManager(std::make_unique<ToolboxManager>()), m_undoStack(nullptr), m_translator(new QTranslator(this)), m_currentLanguage("zh_CN"), m_currentToolType(ElementType::Rectangle), m_isToolSelected(false), m_isCreatingElement(false)
{
    qDebug() << "HMIDesigner constructor started";

    // 设置大小策略
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMinimumSize(800, 600);

    try
    {
        qDebug() << "Setting up basic UI...";
        setupUI();

        qDebug() << "Creating actions...";
        createActions();

        qDebug() << "Connecting signals...";
        connectSignals();

        qDebug() << "Initializing default data sources...";
        initializeDefaultDataSources();

        qDebug() << "HMIDesigner constructor completed successfully";
    }
    catch (const std::exception &e)
    {
        qDebug() << "Exception in HMIDesigner constructor:" << e.what();
        throw;
    }
    catch (...)
    {
        qDebug() << "Unknown exception in HMIDesigner constructor";
        throw;
    }
}

HMIDesigner::~HMIDesigner()
{
    // 析构函数
}

void HMIDesigner::setMainWindow(QMainWindow *mainWindow)
{
    m_mainWindow = mainWindow;

    // 主窗口设置后，立即设置菜单栏、工具栏等
    if (m_mainWindow)
    {
        setupMenuBar();
        setupToolBar();
        setupBottomToolBar(); // 添加底部工具栏
        setupDockWidgets();   // 设置状态栏
        if (m_mainWindow->statusBar())
        {
            // 创建坐标显示标签
            m_coordinatesLabel = new QLabel("X: 0, Y: 0");
            m_coordinatesLabel->setMinimumWidth(100);
            m_mainWindow->statusBar()->addPermanentWidget(m_coordinatesLabel);

            // 创建选择信息标签
            m_selectionInfoLabel = new QLabel("No selection");
            m_selectionInfoLabel->setMinimumWidth(150);
            m_mainWindow->statusBar()->addPermanentWidget(m_selectionInfoLabel);

            m_mainWindow->statusBar()->showMessage("准备就绪");
        }
    }
}

void HMIDesigner::showStatusMessage(const QString &message, int timeout)
{
    if (m_mainWindow && m_mainWindow->statusBar())
    {
        m_mainWindow->statusBar()->showMessage(message, timeout);
    }
}

bool HMIDesigner::newProject()
{
    // 创建新项目的实现
    m_projectFilePath.clear();
    m_projectModified = false;
    m_scene->clear();
    m_selectedElements.clear();

    setCanvasSize(m_canvasSize);
    emit projectChanged();
    return true;
}

bool HMIDesigner::openProject(const QString &filePath)
{
    // 打开项目的实现
    QString path = filePath;
    if (path.isEmpty())
    {
        path = QFileDialog::getOpenFileName(this, tr("Open Project"), "", tr("SCADA Projects (*.json)"));
    }

    if (!path.isEmpty())
    {
        // TODO: 实现项目文件加载逻辑
        m_projectFilePath = path;
        m_projectModified = false;
        emit projectChanged();
        return true;
    }
    return false;
}

bool HMIDesigner::saveProject()
{
    if (m_projectFilePath.isEmpty())
    {
        return saveProjectAs("");
    }

    // TODO: 实现保存逻辑
    m_projectModified = false;
    emit projectChanged();
    return true;
}

bool HMIDesigner::saveProjectAs(const QString &filePath)
{
    QString path = filePath;
    if (path.isEmpty())
    {
        path = QFileDialog::getSaveFileName(this, tr("Save Project"), "", tr("SCADA Projects (*.json)"));
    }

    if (!path.isEmpty())
    {
        m_projectFilePath = path;
        return saveProject();
    }
    return false;
}

void HMIDesigner::closeProject()
{
    if (m_projectModified)
    {
        int ret = QMessageBox::question(this, tr("Save Changes"),
                                        tr("The project has been modified. Do you want to save changes?"),
                                        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        if (ret == QMessageBox::Save)
        {
            if (!saveProject())
            {
                return;
            }
        }
        else if (ret == QMessageBox::Cancel)
        {
            return;
        }
    }

    m_scene->clear();
    m_projectFilePath.clear();
    m_projectModified = false;
    m_selectedElements.clear();
    emit projectChanged();
}

void HMIDesigner::addElement(ElementType type, const QPointF &position)
{
    m_isCreatingElement = true;

    // 使用Command模式创建元素
    GraphicElement::ElementType gType = static_cast<GraphicElement::ElementType>(type);
    createElementCommand(gType, position);
    qDebug() << "Element creation command executed for type:" << static_cast<int>(type) << "at position:" << position;

    m_isCreatingElement = false;
}

void HMIDesigner::deleteSelectedElements()
{
    qDebug() << "HMIDesigner::deleteSelectedElements() called";

    // 获取场景中所有选中的元素
    QList<QGraphicsItem *> selectedItems = m_scene->selectedItems();
    QList<GraphicElement *> elementsToDelete;

    qDebug() << "Scene selected items count:" << selectedItems.size();
    qDebug() << "m_selectedElements count:" << m_selectedElements.size();

    // 筛选出GraphicElement类型的元素
    for (QGraphicsItem *item : selectedItems)
    {
        GraphicElement *element = qgraphicsitem_cast<GraphicElement *>(item);
        if (element)
        {
            qDebug() << "Found selected element:" << element->name() << "at" << element->pos();
            elementsToDelete.append(element);
        }
    }

    // 如果场景中没有选中的元素，使用m_selectedElements列表
    if (elementsToDelete.isEmpty())
    {
        qDebug() << "No scene selection, using m_selectedElements";
        elementsToDelete = m_selectedElements;
    }

    if (!elementsToDelete.isEmpty())
    {
        qDebug() << "Deleting" << elementsToDelete.size() << "elements using Command pattern";
        // 使用Command模式删除元素
        deleteElements(elementsToDelete);

        // 清理选中列表
        m_selectedElements.clear();
        m_projectModified = true;
        emit projectChanged();
    }
    else
    {
        qDebug() << "No elements to delete";
    }
}

void HMIDesigner::copySelectedElements()
{
    // 将选中的元素信息保存到剪贴板
    if (m_selectedElements.isEmpty())
        return;

    QJsonArray elementsArray;
    for (GraphicElement *element : m_selectedElements)
    {
        QJsonObject elementObj;
        elementObj["type"] = static_cast<int>(element->elementType());
        elementObj["name"] = element->name();
        elementObj["x"] = element->pos().x();
        elementObj["y"] = element->pos().y();
        elementObj["dataSource"] = element->dataSource();

        // 保存属性
        QJsonObject propertiesObj;
        QVariantMap properties = element->properties();
        for (auto it = properties.begin(); it != properties.end(); ++it)
        {
            propertiesObj[it.key()] = QJsonValue::fromVariant(it.value());
        }
        elementObj["properties"] = propertiesObj;

        elementsArray.append(elementObj);
    }

    QJsonDocument doc(elementsArray);
    QApplication::clipboard()->setText(doc.toJson());
}

void HMIDesigner::pasteElements()
{
    QString clipboardText = QApplication::clipboard()->text();
    if (clipboardText.isEmpty())
        return;

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(clipboardText.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError)
        return;

    QJsonArray elementsArray = doc.array();
    QPointF offset(20, 20); // 粘贴偏移量

    // 清除当前选择
    m_scene->clearSelection();
    m_selectedElements.clear();

    for (const QJsonValue &value : elementsArray)
    {
        QJsonObject elementObj = value.toObject();

        ElementType type = static_cast<ElementType>(elementObj["type"].toInt());
        GraphicElement *element = createGraphicElement(type);
        if (!element)
            continue;

        element->setName(elementObj["name"].toString() + "_copy");
        element->setPos(elementObj["x"].toDouble() + offset.x(),
                        elementObj["y"].toDouble() + offset.y());
        element->setDataSource(elementObj["dataSource"].toString());

        // 恢复属性
        QJsonObject propertiesObj = elementObj["properties"].toObject();
        QVariantMap properties;
        for (auto it = propertiesObj.begin(); it != propertiesObj.end(); ++it)
        {
            properties[it.key()] = it.value().toVariant();
        }
        element->setProperties(properties);

        m_scene->addItem(element);
        element->setSelected(true);
        m_selectedElements.append(element);

        emit elementAdded(element);
    }

    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::groupSelectedElements()
{
    if (m_selectedElements.size() < 2)
        return;

    // TODO: 实现元素分组功能
    // 创建一个组容器，将选中的元素添加到组中
    // 这里需要实现GroupElement类或使用QGraphicsItemGroup

    QMessageBox::information(this, "Group", "Group functionality will be implemented in future version.");
}

void HMIDesigner::ungroupSelectedElements()
{
    // TODO: 实现取消分组功能
    QMessageBox::information(this, "Ungroup", "Ungroup functionality will be implemented in future version.");
}

void HMIDesigner::setCanvasSize(const QSize &size)
{
    m_canvasSize = size;
    m_scene->setSceneRect(0, 0, size.width(), size.height());
}

QSize HMIDesigner::getCanvasSize() const
{
    return m_canvasSize;
}

void HMIDesigner::setGridSize(int size)
{
    m_gridSize = size;
    if (m_view)
    {
        m_view->setGridSize(size);
    }
}

int HMIDesigner::getGridSize() const
{
    return m_gridSize;
}

void HMIDesigner::setSnapToGrid(bool enabled)
{
    m_snapToGrid = enabled;
    if (m_view)
    {
        m_view->setSnapToGrid(enabled);
    }
}

bool HMIDesigner::isSnapToGrid() const
{
    return m_snapToGrid;
}

void HMIDesigner::setupUI()
{
    qDebug() << "HMIDesigner::setupUI() started";

    // 初始化撤销栈
    qDebug() << "Initializing undo stack...";
    m_undoStack = new QUndoStack(this);
    m_undoStack->setUndoLimit(50); // 设置撤销限制为50步

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // 设置图形视图为主要内容
    qDebug() << "Setting up graphics view...";
    mainLayout->addWidget(m_view);
    m_view->setVisible(true);

    // 配置图形视图
    qDebug() << "Configuring graphics view...";
    m_view->setDragMode(QGraphicsView::RubberBandDrag);
    m_view->setRenderHint(QPainter::Antialiasing);
    m_view->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    m_view->setMinimumSize(400, 300); // 设置场景
    qDebug() << "Setting up scene...";
    m_scene->setSceneRect(0, 0, m_canvasSize.width(), m_canvasSize.height());
    m_scene->setBackgroundBrush(Qt::white); // 初始化网格设置
    qDebug() << "Initializing grid settings...";
    m_view->setShowGrid(m_showGrid);
    m_view->setGridSize(m_gridSize);
    m_view->setSnapToGrid(m_snapToGrid);

    qDebug() << "Scene rect:" << m_scene->sceneRect();
    qDebug() << "View size:" << m_view->size();

    // 注意：菜单栏、工具栏、停靠窗口将在setMainWindow中设置

    // 创建属性面板并添加到右侧
    m_propertiesPanel = new DevicePropertiesPanel(this);
    QDockWidget *propertyDock = new QDockWidget(tr("属性面板"), this);
    propertyDock->setWidget(m_propertiesPanel);
    propertyDock->setAllowedAreas(Qt::RightDockWidgetArea);
    propertyDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    if (auto mainWin = qobject_cast<QMainWindow *>(parentWidget()))
    {
        mainWin->addDockWidget(Qt::RightDockWidgetArea, propertyDock);
    }
    else
    {
        // 如果不是主窗口，直接添加到布局
        mainLayout->addWidget(m_propertiesPanel);
    }

    // 设置布局
    setLayout(mainLayout);
    qDebug() << "HMIDesigner::setupUI() completed";
}

void HMIDesigner::setupMenuBar()
{
    if (!m_mainWindow)
    {
        qDebug() << "Warning: m_mainWindow is null, cannot setup menu bar";
        return;
    }

    // 文件菜单 / File Menu
    QMenu *fileMenu = m_mainWindow->menuBar()->addMenu(tr("&File"));
    QAction *newAction = fileMenu->addAction(tr("&New Project"));
    QAction *openAction = fileMenu->addAction(tr("&Open Project"));
    QAction *saveAction = fileMenu->addAction(tr("&Save Project"));
    QAction *saveAsAction = fileMenu->addAction(tr("Save &As..."));
    fileMenu->addSeparator();
    QAction *newProjectWizardAction = fileMenu->addAction(tr("New Project &Wizard..."));
    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction(tr("E&xit"));

    // 项目菜单 / Project Menu
    QMenu *projectMenu = m_mainWindow->menuBar()->addMenu(tr("&Project"));
    QAction *projectPropertiesAction = projectMenu->addAction(tr("Project &Properties..."));
    QAction *addPageAction = projectMenu->addAction(tr("Add &Page..."));
    QAction *addVariableAction = projectMenu->addAction(tr("Add &Variable..."));
    QAction *projectSettingsAction = projectMenu->addAction(tr("Project &Settings...")); // 编辑菜单 / Edit Menu
    QMenu *editMenu = m_mainWindow->menuBar()->addMenu(tr("&Edit"));

    // 使用撤销栈标准的Action - 这样可以确保状态同步
    QAction *undoAction = m_undoStack->createUndoAction(this, tr("&Undo"));
    QAction *redoAction = m_undoStack->createRedoAction(this, tr("&Redo"));

    // 设置快捷键
    undoAction->setShortcut(QKeySequence::Undo); // Ctrl+Z
    redoAction->setShortcut(QKeySequence::Redo); // Ctrl+Y 或 Ctrl+Shift+Z

    // 添加到菜单
    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);

    // 添加调试信息
    qDebug() << "Created standard undo/redo actions";
    qDebug() << "Undo shortcut:" << undoAction->shortcut().toString();
    qDebug() << "Redo shortcut:" << redoAction->shortcut().toString();
    editMenu->addSeparator();
    QAction *cutAction = editMenu->addAction(tr("Cu&t"));
    QAction *copyAction = editMenu->addAction(tr("&Copy"));
    QAction *pasteAction = editMenu->addAction(tr("&Paste"));
    QAction *deleteAction = editMenu->addAction(tr("&Delete"));
    editMenu->addSeparator();
    QAction *selectAllAction = editMenu->addAction(tr("Select &All"));

    // 视图菜单 / View Menu
    QMenu *viewMenu = m_mainWindow->menuBar()->addMenu(tr("&View"));
    QAction *zoomInAction = viewMenu->addAction(tr("Zoom &In"));
    QAction *zoomOutAction = viewMenu->addAction(tr("Zoom &Out"));
    QAction *zoomFitAction = viewMenu->addAction(tr("&Fit to Window"));
    QAction *zoomResetAction = viewMenu->addAction(tr("&Reset Zoom"));
    viewMenu->addSeparator();
    QAction *showGridAction = viewMenu->addAction(tr("Show &Grid"));
    showGridAction->setCheckable(true);
    showGridAction->setChecked(m_showGrid);
    QAction *snapToGridAction = viewMenu->addAction(tr("&Snap to Grid"));
    snapToGridAction->setCheckable(true);
    snapToGridAction->setChecked(m_snapToGrid);
    QAction *showAlignmentGuidesAction = viewMenu->addAction(tr("Show &Alignment Guides"));
    showAlignmentGuidesAction->setCheckable(true);
    showAlignmentGuidesAction->setChecked(true); // 默认开启对齐辅助线
    QAction *gridSettingsAction = viewMenu->addAction(tr("Grid &Settings..."));

    // 平移模式子菜单
    QMenu *panModeMenu = viewMenu->addMenu(tr("Pan &Mode"));
    QActionGroup *panModeGroup = new QActionGroup(this);
    QAction *leftButtonPanAction = panModeMenu->addAction(tr("&Left Button Drag"));
    leftButtonPanAction->setCheckable(true);
    leftButtonPanAction->setChecked(false);
    panModeGroup->addAction(leftButtonPanAction);

    QAction *spaceLeftButtonPanAction = panModeMenu->addAction(tr("&Space + Left Button"));
    spaceLeftButtonPanAction->setCheckable(true);
    spaceLeftButtonPanAction->setChecked(true); // 设为默认选中
    panModeGroup->addAction(spaceLeftButtonPanAction);

    QAction *middleButtonPanAction = panModeMenu->addAction(tr("&Middle Button Only"));
    middleButtonPanAction->setCheckable(true);
    panModeGroup->addAction(middleButtonPanAction);

    viewMenu->addSeparator();
    QAction *showToolboxAction = viewMenu->addAction(tr("Show Tool&box"));
    showToolboxAction->setCheckable(true);
    showToolboxAction->setChecked(true);
    QAction *showPropertyAction = viewMenu->addAction(tr("Show &Properties"));
    showPropertyAction->setCheckable(true);
    showPropertyAction->setChecked(true);
    QAction *showProjectTreeAction = viewMenu->addAction(tr("Show Project &Tree"));
    showProjectTreeAction->setCheckable(true);
    showProjectTreeAction->setChecked(true);

    // 对象菜单 / Object Menu
    QMenu *objectMenu = m_mainWindow->menuBar()->addMenu(tr("&Object"));
    QAction *alignLeftAction = objectMenu->addAction(tr("Align &Left"));
    QAction *alignRightAction = objectMenu->addAction(tr("Align &Right"));
    QAction *alignTopAction = objectMenu->addAction(tr("Align &Top"));
    QAction *alignBottomAction = objectMenu->addAction(tr("Align &Bottom"));
    QAction *alignHCenterAction = objectMenu->addAction(tr("Align &Horizontal Center"));
    QAction *alignVCenterAction = objectMenu->addAction(tr("Align &Vertical Center"));
    objectMenu->addSeparator();
    // 添加分布功能菜单项
    QAction *distributeHorizontallyAction = objectMenu->addAction(tr("Distribute &Horizontally"));
    QAction *distributeVerticallyAction = objectMenu->addAction(tr("Distribute &Vertically"));
    QAction *distributeHSpacingAction = objectMenu->addAction(tr("Distribute H&orizontal Spacing"));
    QAction *distributeVSpacingAction = objectMenu->addAction(tr("Distribute V&ertical Spacing"));
    objectMenu->addSeparator();
    QAction *bringToFrontAction = objectMenu->addAction(tr("Bring to &Front"));
    QAction *sendToBackAction = objectMenu->addAction(tr("Send to &Back"));
    QAction *groupAction = objectMenu->addAction(tr("&Group"));
    QAction *ungroupAction = objectMenu->addAction(tr("&Ungroup"));

    // 语言菜单 / Language Menu
    QMenu *languageMenu = m_mainWindow->menuBar()->addMenu(tr("&Language"));
    QAction *englishAction = languageMenu->addAction(tr("&English"));
    englishAction->setCheckable(true);
    englishAction->setChecked(m_currentLanguage == "en_US");
    QAction *chineseAction = languageMenu->addAction(tr("&Chinese"));
    chineseAction->setCheckable(true);
    chineseAction->setChecked(m_currentLanguage == "zh_CN");

    // 语言菜单动作组
    QActionGroup *languageGroup = new QActionGroup(this);
    languageGroup->addAction(englishAction);
    languageGroup->addAction(chineseAction);
    languageGroup->setExclusive(true);

    // 帮助菜单 / Help Menu
    QMenu *helpMenu = m_mainWindow->menuBar()->addMenu(tr("&Help"));
    QAction *userManualAction = helpMenu->addAction(tr("&User Manual"));
    QAction *apiReferenceAction = helpMenu->addAction(tr("&API Reference"));
    QAction *examplesAction = helpMenu->addAction(tr("&Examples"));
    helpMenu->addSeparator();
    QAction *checkUpdatesAction = helpMenu->addAction(tr("Check for &Updates"));
    helpMenu->addSeparator();
    QAction *aboutAction = helpMenu->addAction(tr("&About"));

    // 连接信号 - 文件菜单
    connect(newAction, &QAction::triggered, this, &HMIDesigner::newProject);
    connect(openAction, &QAction::triggered, [this]()
            { openProject(""); });
    connect(saveAction, &QAction::triggered, this, &HMIDesigner::saveProject);
    connect(saveAsAction, &QAction::triggered, [this]()
            { saveProjectAs(""); });
    connect(exitAction, &QAction::triggered, [this]()
            { 
        if (m_mainWindow) m_mainWindow->close(); }); // 连接信号 - 编辑菜单
    // 注意：undoAction 和 redoAction 是由 QUndoStack 创建的标准 Action，
    // 它们已经自动连接了 undo/redo 功能，不需要手动连接
    qDebug() << "Undo/Redo actions are auto-connected by QUndoStack";

    // 其他编辑操作的连接
    connect(deleteAction, &QAction::triggered, this, &HMIDesigner::deleteSelectedElements);
    connect(copyAction, &QAction::triggered, this, &HMIDesigner::copySelectedElements);
    connect(pasteAction, &QAction::triggered, this, &HMIDesigner::pasteElements);

    // 连接信号 - 对象菜单
    connect(alignLeftAction, &QAction::triggered, this, &HMIDesigner::alignLeft);
    connect(alignRightAction, &QAction::triggered, this, &HMIDesigner::alignRight);
    connect(alignTopAction, &QAction::triggered, this, &HMIDesigner::alignTop);
    connect(alignBottomAction, &QAction::triggered, this, &HMIDesigner::alignBottom);
    connect(alignHCenterAction, &QAction::triggered, this, &HMIDesigner::alignHCenter);
    connect(alignVCenterAction, &QAction::triggered, this, &HMIDesigner::alignVCenter);

    // 连接分布功能信号
    connect(distributeHorizontallyAction, &QAction::triggered, this, &HMIDesigner::distributeHorizontally);
    connect(distributeVerticallyAction, &QAction::triggered, this, &HMIDesigner::distributeVertically);
    connect(distributeHSpacingAction, &QAction::triggered, this, &HMIDesigner::distributeHSpacing);
    connect(distributeVSpacingAction, &QAction::triggered, this, &HMIDesigner::distributeVSpacing);

    connect(bringToFrontAction, &QAction::triggered, this, &HMIDesigner::bringToFront);
    connect(sendToBackAction, &QAction::triggered, this, &HMIDesigner::sendToBack);
    connect(groupAction, &QAction::triggered, this, &HMIDesigner::groupSelectedElements);
    connect(ungroupAction, &QAction::triggered, this, &HMIDesigner::ungroupSelectedElements); // 连接信号 - 视图菜单
    connect(showGridAction, &QAction::toggled, [this](bool checked)
            {
                m_showGrid = checked;
                if (m_view) {
                    m_view->setShowGrid(m_showGrid);
                } });
    connect(snapToGridAction, &QAction::toggled, this, &HMIDesigner::setSnapToGrid);
    connect(showAlignmentGuidesAction, &QAction::toggled, [this](bool checked)
            {
                if (m_view) {
                    m_view->setShowAlignmentGuides(checked);
                } });
    connect(gridSettingsAction, &QAction::triggered, this, &HMIDesigner::onGridSettings);

    // 连接信号 - 平移模式切换
    connect(leftButtonPanAction, &QAction::triggered, [this]()
            {
        if (m_view) m_view->setPanMode(DesignerGraphicsView::PanMode::LeftButton); });
    connect(spaceLeftButtonPanAction, &QAction::triggered, [this]()
            {
        if (m_view) m_view->setPanMode(DesignerGraphicsView::PanMode::SpaceLeftButton); });
    connect(middleButtonPanAction, &QAction::triggered, [this]()
            {
        if (m_view) m_view->setPanMode(DesignerGraphicsView::PanMode::MiddleButton); });

    // 连接信号 - 停靠窗口显示/隐藏
    connect(showToolboxAction, &QAction::toggled, [this](bool checked)
            {
        if (m_toolboxDock) m_toolboxDock->setVisible(checked); });
    connect(showPropertyAction, &QAction::toggled, [this](bool checked)
            {
        if (m_propertyDock) m_propertyDock->setVisible(checked); });
    connect(showProjectTreeAction, &QAction::toggled, [this](bool checked)
            {
        if (m_projectTreeDock) m_projectTreeDock->setVisible(checked); });

    // 连接信号 - 语言菜单
    connect(englishAction, &QAction::triggered, this, &HMIDesigner::onSwitchToEnglish);
    connect(chineseAction, &QAction::triggered, this, &HMIDesigner::onSwitchToChinese);

    // 连接信号 - 帮助菜单
    connect(aboutAction, &QAction::triggered, [this]()
            { QMessageBox::about(this, tr("About SCADA Designer"),
                                 tr("Industrial SCADA Designer v1.0.0\n\n"
                                    "A professional industrial automation design tool.\n\n"
                                    "Copyright © 2025 Industrial Automation Solutions")); });

    // 撤销栈状态已由标准 Action 自动处理
    if (m_undoStack)
    {
        qDebug() << "Undo stack initialized successfully";
        qDebug() << "Initial undo stack state:";
        qDebug() << "  - canUndo:" << m_undoStack->canUndo();
        qDebug() << "  - canRedo:" << m_undoStack->canRedo();
        qDebug() << "  - count:" << m_undoStack->count();
    }
    else
    {
        qDebug() << "ERROR: m_undoStack is null!";
    }
}

void HMIDesigner::setupToolBar()
{
    if (!m_mainWindow)
    {
        qDebug() << "Warning: m_mainWindow is null, cannot setup tool bar";
        return;
    }

    QToolBar *mainToolBar = m_mainWindow->addToolBar(tr("Main"));

    // 文件操作
    QAction *newAction = mainToolBar->addAction(tr("New"));
    newAction->setIcon(QIcon(":/icons/new.png"));
    newAction->setToolTip(tr("New Project"));

    QAction *openAction = mainToolBar->addAction(tr("Open"));
    openAction->setIcon(QIcon(":/icons/open.png"));
    openAction->setToolTip(tr("Open Project"));

    QAction *saveAction = mainToolBar->addAction(tr("Save"));
    saveAction->setIcon(QIcon(":/icons/save.png"));
    saveAction->setToolTip(tr("Save Project"));

    mainToolBar->addSeparator();

    // 编辑操作 - 使用标准撤销/重做Action
    if (m_undoStack)
    {
        QAction *undoAction = m_undoStack->createUndoAction(mainToolBar, tr("Undo"));
        undoAction->setIcon(QIcon(":/icons/undo.png"));
        mainToolBar->addAction(undoAction);

        QAction *redoAction = m_undoStack->createRedoAction(mainToolBar, tr("Redo"));
        redoAction->setIcon(QIcon(":/icons/redo.png"));
        mainToolBar->addAction(redoAction);
    }

    mainToolBar->addSeparator();

    QAction *cutAction = mainToolBar->addAction(tr("Cut"));
    cutAction->setIcon(QIcon(":/icons/cut.png"));
    cutAction->setToolTip(tr("Cut"));

    QAction *copyAction = mainToolBar->addAction(tr("Copy"));
    copyAction->setIcon(QIcon(":/icons/copy.png"));
    copyAction->setToolTip(tr("Copy"));

    QAction *pasteAction = mainToolBar->addAction(tr("Paste"));
    pasteAction->setIcon(QIcon(":/icons/paste.png"));
    pasteAction->setToolTip(tr("Paste"));

    QAction *deleteAction = mainToolBar->addAction(tr("Delete"));
    deleteAction->setIcon(QIcon(":/icons/delete.png"));
    deleteAction->setToolTip(tr("Delete"));

    mainToolBar->addSeparator();

    // 对齐操作
    QAction *alignLeftAction = mainToolBar->addAction(tr("Align Left"));
    alignLeftAction->setIcon(QIcon(":/icons/align_left.png"));
    alignLeftAction->setToolTip(tr("Align Left"));

    QAction *alignRightAction = mainToolBar->addAction(tr("Align Right"));
    alignRightAction->setIcon(QIcon(":/icons/align_right.png"));
    alignRightAction->setToolTip(tr("Align Right"));

    QAction *alignTopAction = mainToolBar->addAction(tr("Align Top"));
    alignTopAction->setIcon(QIcon(":/icons/align_top.png"));
    alignTopAction->setToolTip(tr("Align Top"));

    QAction *alignBottomAction = mainToolBar->addAction(tr("Align Bottom"));
    alignBottomAction->setIcon(QIcon(":/icons/align_bottom.png"));
    alignBottomAction->setToolTip(tr("Align Bottom"));

    QAction *alignHCenterAction = mainToolBar->addAction(tr("Align Center"));
    alignHCenterAction->setIcon(QIcon(":/icons/align_hcenter.png"));
    alignHCenterAction->setToolTip(tr("Align Horizontal Center"));

    QAction *alignVCenterAction = mainToolBar->addAction(tr("Align Middle"));
    alignVCenterAction->setIcon(QIcon(":/icons/align_vcenter.png"));
    alignVCenterAction->setToolTip(tr("Align Vertical Center"));

    mainToolBar->addSeparator();

    // 分布操作
    QAction *distributeHAction = mainToolBar->addAction(tr("Distribute H"));
    distributeHAction->setIcon(QIcon(":/icons/distribute_h.png"));
    distributeHAction->setToolTip(tr("Distribute Horizontally"));

    QAction *distributeVAction = mainToolBar->addAction(tr("Distribute V"));
    distributeVAction->setIcon(QIcon(":/icons/distribute_v.png"));
    distributeVAction->setToolTip(tr("Distribute Vertically"));

    mainToolBar->addSeparator();

    // 层级操作
    QAction *bringToFrontAction = mainToolBar->addAction(tr("To Front"));
    bringToFrontAction->setIcon(QIcon(":/icons/bring_front.png"));
    bringToFrontAction->setToolTip(tr("Bring to Front"));

    QAction *sendToBackAction = mainToolBar->addAction(tr("To Back"));
    sendToBackAction->setIcon(QIcon(":/icons/send_back.png"));
    sendToBackAction->setToolTip(tr("Send to Back"));

    QAction *bringForwardAction = mainToolBar->addAction(tr("Forward"));
    bringForwardAction->setIcon(QIcon(":/icons/bring_forward.png"));
    bringForwardAction->setToolTip(tr("Bring Forward"));

    QAction *sendBackwardAction = mainToolBar->addAction(tr("Backward"));
    sendBackwardAction->setIcon(QIcon(":/icons/send_backward.png"));
    sendBackwardAction->setToolTip(tr("Send Backward"));

    mainToolBar->addSeparator();

    // 视图操作
    QAction *zoomInAction = mainToolBar->addAction(tr("Zoom In"));
    zoomInAction->setIcon(QIcon(":/icons/zoom_in.png"));
    zoomInAction->setToolTip(tr("Zoom In"));

    QAction *zoomOutAction = mainToolBar->addAction(tr("Zoom Out"));
    zoomOutAction->setIcon(QIcon(":/icons/zoom_out.png"));
    zoomOutAction->setToolTip(tr("Zoom Out"));

    QAction *zoomFitAction = mainToolBar->addAction(tr("Zoom Fit"));
    zoomFitAction->setIcon(QIcon(":/icons/zoom_fit.png"));
    zoomFitAction->setToolTip(tr("Fit to Window"));

    QAction *zoomActualAction = mainToolBar->addAction(tr("Zoom 100%"));
    zoomActualAction->setIcon(QIcon(":/icons/zoom_actual.png"));
    zoomActualAction->setToolTip(tr("Actual Size"));

    mainToolBar->addSeparator();

    // 网格和对齐辅助
    QAction *toggleGridAction = mainToolBar->addAction(tr("Grid"));
    toggleGridAction->setIcon(QIcon(":/icons/grid.png"));
    toggleGridAction->setToolTip(tr("Toggle Grid"));
    toggleGridAction->setCheckable(true);
    toggleGridAction->setChecked(m_showGrid);

    QAction *toggleSnapAction = mainToolBar->addAction(tr("Snap"));
    toggleSnapAction->setIcon(QIcon(":/icons/snap.png"));
    toggleSnapAction->setToolTip(tr("Snap to Grid"));
    toggleSnapAction->setCheckable(true);
    toggleSnapAction->setChecked(m_snapToGrid);

    // 连接信号 - 文件操作
    connect(newAction, &QAction::triggered, this, &HMIDesigner::onNewProject);
    connect(openAction, &QAction::triggered, this, &HMIDesigner::onOpenProject);
    connect(saveAction, &QAction::triggered, this, &HMIDesigner::onSaveProject);

    // 连接信号 - 编辑操作（撤销/重做已由QUndoStack自动连接）
    connect(cutAction, &QAction::triggered, this, &HMIDesigner::onCut);
    connect(copyAction, &QAction::triggered, this, &HMIDesigner::onCopy);
    connect(pasteAction, &QAction::triggered, this, &HMIDesigner::onPaste);
    connect(deleteAction, &QAction::triggered, this, &HMIDesigner::onDelete);

    // 连接信号 - 对齐操作
    connect(alignLeftAction, &QAction::triggered, this, &HMIDesigner::alignLeft);
    connect(alignRightAction, &QAction::triggered, this, &HMIDesigner::alignRight);
    connect(alignTopAction, &QAction::triggered, this, &HMIDesigner::alignTop);
    connect(alignBottomAction, &QAction::triggered, this, &HMIDesigner::alignBottom);
    connect(alignHCenterAction, &QAction::triggered, this, &HMIDesigner::alignHCenter);
    connect(alignVCenterAction, &QAction::triggered, this, &HMIDesigner::alignVCenter);

    // 连接信号 - 分布操作
    connect(distributeHAction, &QAction::triggered, this, &HMIDesigner::distributeHorizontally);
    connect(distributeVAction, &QAction::triggered, this, &HMIDesigner::distributeVertically);

    // 连接信号 - 层级操作
    connect(bringToFrontAction, &QAction::triggered, this, &HMIDesigner::bringToFront);
    connect(sendToBackAction, &QAction::triggered, this, &HMIDesigner::sendToBack);
    connect(bringForwardAction, &QAction::triggered, this, &HMIDesigner::bringForward);
    connect(sendBackwardAction, &QAction::triggered, this, &HMIDesigner::sendBackward);

    // 连接信号 - 视图操作
    connect(zoomInAction, &QAction::triggered, this, &HMIDesigner::onZoomIn);
    connect(zoomOutAction, &QAction::triggered, this, &HMIDesigner::onZoomOut);
    connect(zoomFitAction, &QAction::triggered, this, &HMIDesigner::onZoomFit);
    connect(zoomActualAction, &QAction::triggered, this, &HMIDesigner::onZoomActual);

    // 连接信号 - 网格和对齐辅助
    connect(toggleGridAction, &QAction::triggered, this, &HMIDesigner::onToggleGrid);
    connect(toggleSnapAction, &QAction::triggered, this, &HMIDesigner::onToggleSnap);

    qDebug() << "Tool bar setup completed with all buttons and connections";
}

void HMIDesigner::setupBottomToolBar()
{
    if (!m_mainWindow)
    {
        qDebug() << "Warning: m_mainWindow is null, cannot setup bottom tool bar";
        return;
    }

    // 创建底部工具栏
    QToolBar *bottomToolBar = m_mainWindow->addToolBar(tr("Edit Tools"));
    bottomToolBar->setObjectName("EditToolBar");
    m_mainWindow->addToolBarBreak(Qt::BottomToolBarArea);
    m_mainWindow->addToolBar(Qt::BottomToolBarArea, bottomToolBar);

    // 选择工具
    QAction *selectAction = bottomToolBar->addAction(tr("Select"));
    selectAction->setIcon(QIcon(":/icons/select.png"));
    selectAction->setToolTip(tr("Selection Tool"));
    selectAction->setCheckable(true);
    selectAction->setChecked(true); // 默认选中

    QAction *panAction = bottomToolBar->addAction(tr("Pan"));
    panAction->setIcon(QIcon(":/icons/pan.png"));
    panAction->setToolTip(tr("Pan Tool"));
    panAction->setCheckable(true);

    // 创建工具组（互斥）
    QActionGroup *toolGroup = new QActionGroup(this);
    toolGroup->addAction(selectAction);
    toolGroup->addAction(panAction);

    bottomToolBar->addSeparator();

    // 精确定位工具
    QLabel *posLabel = new QLabel(tr("Position: "));
    bottomToolBar->addWidget(posLabel);

    QSpinBox *xSpinBox = new QSpinBox();
    xSpinBox->setRange(-9999, 9999);
    xSpinBox->setSuffix(" px");
    xSpinBox->setToolTip(tr("X Position"));
    bottomToolBar->addWidget(xSpinBox);

    QSpinBox *ySpinBox = new QSpinBox();
    ySpinBox->setRange(-9999, 9999);
    ySpinBox->setSuffix(" px");
    ySpinBox->setToolTip(tr("Y Position"));
    bottomToolBar->addWidget(ySpinBox);

    bottomToolBar->addSeparator();

    // 尺寸工具
    QLabel *sizeLabel = new QLabel(tr("Size: "));
    bottomToolBar->addWidget(sizeLabel);

    QSpinBox *widthSpinBox = new QSpinBox();
    widthSpinBox->setRange(1, 9999);
    widthSpinBox->setSuffix(" px");
    widthSpinBox->setToolTip(tr("Width"));
    bottomToolBar->addWidget(widthSpinBox);

    QSpinBox *heightSpinBox = new QSpinBox();
    heightSpinBox->setRange(1, 9999);
    heightSpinBox->setSuffix(" px");
    heightSpinBox->setToolTip(tr("Height"));
    bottomToolBar->addWidget(heightSpinBox);

    bottomToolBar->addSeparator();

    // 缩放显示
    QLabel *zoomLabel = new QLabel(tr("Zoom: "));
    bottomToolBar->addWidget(zoomLabel);

    QComboBox *zoomComboBox = new QComboBox();
    zoomComboBox->addItems({"25%", "50%", "75%", "100%", "125%", "150%", "200%", "300%", "400%"});
    zoomComboBox->setCurrentText("100%");
    zoomComboBox->setEditable(true);
    zoomComboBox->setToolTip(tr("Zoom Level"));
    bottomToolBar->addWidget(zoomComboBox);

    bottomToolBar->addSeparator();

    // 网格设置
    QLabel *gridLabel = new QLabel(tr("Grid: "));
    bottomToolBar->addWidget(gridLabel);

    QSpinBox *gridSizeSpinBox = new QSpinBox();
    gridSizeSpinBox->setRange(5, 100);
    gridSizeSpinBox->setValue(m_gridSize);
    gridSizeSpinBox->setSuffix(" px");
    gridSizeSpinBox->setToolTip(tr("Grid Size"));
    bottomToolBar->addWidget(gridSizeSpinBox);

    // 快速操作按钮
    bottomToolBar->addSeparator();

    QAction *groupAction = bottomToolBar->addAction(tr("Group"));
    groupAction->setIcon(QIcon(":/icons/group.png"));
    groupAction->setToolTip(tr("Group Elements"));

    QAction *ungroupAction = bottomToolBar->addAction(tr("Ungroup"));
    ungroupAction->setIcon(QIcon(":/icons/ungroup.png"));
    ungroupAction->setToolTip(tr("Ungroup Elements"));

    bottomToolBar->addSeparator();

    QAction *lockAction = bottomToolBar->addAction(tr("Lock"));
    lockAction->setIcon(QIcon(":/icons/lock.png"));
    lockAction->setToolTip(tr("Lock Elements"));
    lockAction->setCheckable(true);

    QAction *visibleAction = bottomToolBar->addAction(tr("Visible"));
    visibleAction->setIcon(QIcon(":/icons/visible.png"));
    visibleAction->setToolTip(tr("Toggle Visibility"));
    visibleAction->setCheckable(true);
    visibleAction->setChecked(true);

    // 连接信号
    connect(selectAction, &QAction::triggered, [this]()
            {
        if (m_view) m_view->setDragMode(QGraphicsView::RubberBandDrag);
        qDebug() << "Selection tool activated"; });

    connect(panAction, &QAction::triggered, [this]()
            {
        if (m_view) m_view->setDragMode(QGraphicsView::ScrollHandDrag);
        qDebug() << "Pan tool activated"; });

    // 位置和尺寸变化信号
    connect(xSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int value)
            { updateSelectedElementPosition(value, -1); });

    connect(ySpinBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int value)
            { updateSelectedElementPosition(-1, value); });

    connect(widthSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int value)
            { updateSelectedElementSize(value, -1); });

    connect(heightSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int value)
            { updateSelectedElementSize(-1, value); });

    // 缩放变化信号
    connect(zoomComboBox, &QComboBox::currentTextChanged, [this](const QString &text)
            {
        QString zoomText = text;
        zoomText.remove('%');
        bool ok;
        int zoomPercent = zoomText.toInt(&ok);
        if (ok && m_view) {
            // 使用QGraphicsView的标准缩放方法
            qreal scaleFactor = zoomPercent / 100.0;
            m_view->setTransform(QTransform::fromScale(scaleFactor, scaleFactor));
        } });

    // 网格大小变化信号
    connect(gridSizeSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int value)
            { setGridSize(value); });

    // 组合操作信号
    connect(groupAction, &QAction::triggered, this, &HMIDesigner::groupSelectedElements);
    connect(ungroupAction, &QAction::triggered, this, &HMIDesigner::ungroupSelectedElements);

    // 锁定和可见性信号
    connect(lockAction, &QAction::triggered, [this](bool checked)
            {
        // TODO: 实现锁定功能
        qDebug() << "Lock action:" << checked; });

    connect(visibleAction, &QAction::triggered, [this](bool checked)
            {
        // TODO: 实现可见性切换功能  
        qDebug() << "Visibility action:" << checked; });

    // 保存引用以便后续更新
    m_positionXSpinBox = xSpinBox;
    m_positionYSpinBox = ySpinBox;
    m_widthSpinBox = widthSpinBox;
    m_heightSpinBox = heightSpinBox;
    m_zoomComboBox = zoomComboBox;

    qDebug() << "Bottom tool bar setup completed";
}
void HMIDesigner::setupDockWidgets()
{
    qDebug() << "HMIDesigner::setupDockWidgets() started";

    if (!m_mainWindow)
    {
        qDebug() << "Warning: m_mainWindow is null, cannot setup dock widgets";
        return;
    }

    qDebug() << "Setting up toolbox...";
    setupToolbox();

    qDebug() << "Setting up project tree panel...";
    setupProjectTreePanel();

    qDebug() << "Setting up property panel...";
    setupPropertyPanel();

    qDebug() << "Setting up layer panel...";
    setupLayerPanel();

    qDebug() << "Setting up data point panel...";
    setupDataPointPanel();

    // 设置停靠窗口的位置和大小
    qDebug() << "Adding dock widgets...";
    if (m_toolboxDock)
    {
        m_mainWindow->addDockWidget(Qt::LeftDockWidgetArea, m_toolboxDock);
        m_toolboxDock->setVisible(true);
        m_toolboxDock->setMinimumWidth(250);
        m_toolboxDock->setMaximumWidth(350);
        m_toolboxDock->resize(250, 600);
        m_toolboxDock->setFloating(false);
        qDebug() << "Toolbox dock added and made visible";
    }
    else
    {
        qDebug() << "ERROR: m_toolboxDock is null";
    }

    if (m_projectTreeDock)
    {
        m_mainWindow->addDockWidget(Qt::LeftDockWidgetArea, m_projectTreeDock);
        m_projectTreeDock->setVisible(true);
        m_projectTreeDock->setMinimumWidth(250);
        m_projectTreeDock->setMaximumWidth(350);
        m_projectTreeDock->resize(250, 400);
        m_projectTreeDock->setFloating(false);
        qDebug() << "Project tree dock added and made visible";
    }
    else
    {
        qDebug() << "ERROR: m_projectTreeDock is null";
    }

    if (m_propertyDock)
    {
        m_mainWindow->addDockWidget(Qt::RightDockWidgetArea, m_propertyDock);
        m_propertyDock->setVisible(true);
        m_propertyDock->setMinimumWidth(250);
        m_propertyDock->setMaximumWidth(350);
        m_propertyDock->resize(280, 600);
        m_propertyDock->setFloating(false);
        qDebug() << "Property dock added and made visible";
    }
    else
    {
        qDebug() << "ERROR: m_propertyDock is null";
    }

    if (m_layerDock)
    {
        m_mainWindow->addDockWidget(Qt::RightDockWidgetArea, m_layerDock);
        m_layerDock->setVisible(true);
        m_layerDock->setFloating(false);
        qDebug() << "Layer dock added and made visible";
    }
    else
    {
        qDebug() << "ERROR: m_layerDock is null";
    }

    if (m_dataPointDock)
    {
        m_mainWindow->addDockWidget(Qt::RightDockWidgetArea, m_dataPointDock);
        m_dataPointDock->setVisible(true);
        m_dataPointDock->setFloating(false);
        qDebug() << "Data point dock added and made visible";
    }
    else
    {
        qDebug() << "ERROR: m_dataPointDock is null";
    }

    // 使工具箱和项目树共享左侧空间
    qDebug() << "Setting up left side tabified dock widgets...";
    if (m_toolboxDock && m_projectTreeDock)
    {
        m_mainWindow->tabifyDockWidget(m_toolboxDock, m_projectTreeDock);
        // 默认显示工具箱
        m_toolboxDock->raise();
    }

    // 使属性面板、图层面板、数据点面板共享右侧空间
    qDebug() << "Setting up right side tabified dock widgets...";
    if (m_propertyDock && m_layerDock && m_dataPointDock)
    {
        m_mainWindow->tabifyDockWidget(m_propertyDock, m_layerDock);
        m_mainWindow->tabifyDockWidget(m_layerDock, m_dataPointDock);

        // 默认显示属性面板
        qDebug() << "Raising property dock...";
        m_propertyDock->raise();
    }

    qDebug() << "HMIDesigner::setupDockWidgets() completed";
}

void HMIDesigner::setupToolbox()
{
    qDebug() << "HMIDesigner::setupToolbox() started";

    // 创建工具箱停靠窗口
    qDebug() << "Creating toolbox dock widget...";
    m_toolboxDock = new QDockWidget(tr("Toolbox"), this);

    qDebug() << "Creating ToolboxWidget...";
    m_toolbox = new ToolboxWidget();
    m_toolbox->setHeaderHidden(true);
    m_toolboxDock->setWidget(m_toolbox);

    qDebug() << "Initializing modular toolbox system...";

    // 初始化工具箱管理器
    if (m_toolboxManager)
    {
        m_toolboxManager->initializeToolboxes();
        m_toolboxManager->populateTreeWidget(m_toolbox);
    }

    // 连接工具箱点击事件
    qDebug() << "Connecting toolbox item clicked signal...";
    connect(m_toolbox, &QTreeWidget::itemClicked, this, &HMIDesigner::onToolboxItemClicked);
    qDebug() << "Modular environmental island toolbox setup completed successfully";
}

void HMIDesigner::setupPropertyPanel()
{
    qDebug() << "HMIDesigner::setupPropertyPanel() started";

    // 创建属性面板停靠窗口
    m_propertyDock = new QDockWidget(tr("Properties"), this);
    m_propertyBrowser = new QTableWidget();
    m_propertyBrowser->setColumnCount(2);
    QStringList headers;
    headers << tr("Property") << tr("Value");
    m_propertyBrowser->setHorizontalHeaderLabels(headers);
    m_propertyBrowser->horizontalHeader()->setStretchLastSection(true);
    m_propertyBrowser->verticalHeader()->setVisible(false);
    m_propertyDock->setWidget(m_propertyBrowser);
    // 连接属性变化事件
    connect(m_propertyBrowser, &QTableWidget::cellChanged,
            [this](int row, int column)
            {
                if (column == 1)
                { // 值列
                    QString property = m_propertyBrowser->item(row, 0)->text();
                    QString value = m_propertyBrowser->item(row, 1)->text();
                    onPropertyChanged(property, value);
                }
            });

    qDebug() << "HMIDesigner::setupPropertyPanel() completed";
}

void HMIDesigner::setupLayerPanel()
{
    // 创建图层面板停靠窗口
    m_layerDock = new QDockWidget(tr("Layers"), this);
    m_layerPanel = new QTreeWidget();
    QStringList layerHeaders;
    layerHeaders << tr("Layer") << tr("Visible");
    m_layerPanel->setHeaderLabels(layerHeaders);
    m_layerDock->setWidget(m_layerPanel);

    // 添加默认图层
    QTreeWidgetItem *backgroundLayer = new QTreeWidgetItem(m_layerPanel);
    backgroundLayer->setText(0, tr("Background"));
    backgroundLayer->setCheckState(1, Qt::Checked);

    QTreeWidgetItem *mainLayer = new QTreeWidgetItem(m_layerPanel);
    mainLayer->setText(0, tr("Main"));
    mainLayer->setCheckState(1, Qt::Checked);
    QTreeWidgetItem *foregroundLayer = new QTreeWidgetItem(m_layerPanel);
    foregroundLayer->setText(0, tr("Foreground"));
    foregroundLayer->setCheckState(1, Qt::Checked);

    // 连接图层可见性变化事件
    connect(m_layerPanel, &QTreeWidget::itemChanged,
            [this](QTreeWidgetItem *item, int column)
            {
                if (column == 1)
                { // 可见性列
                  // TODO: 实现图层可见性控制
                }
            });
}

void HMIDesigner::setupDataPointPanel()
{
    // 创建数据点面板停靠窗口
    m_dataPointDock = new QDockWidget(tr("Data Points"), this);
    m_dataPointPanel = new QTreeWidget();
    QStringList dataHeaders;
    dataHeaders << tr("Tag Name") << tr("Value") << tr("Quality") << tr("Timestamp");
    m_dataPointPanel->setHeaderLabels(dataHeaders);
    m_dataPointDock->setWidget(m_dataPointPanel);
    // 添加PLC数据源示例
    QTreeWidgetItem *plcGroup = new QTreeWidgetItem(m_dataPointPanel);
    plcGroup->setText(0, "PLC1 - Modbus TCP");
    plcGroup->setExpanded(true);

    QTreeWidgetItem *plcTempTag = new QTreeWidgetItem(plcGroup);
    plcTempTag->setText(0, "PLC1.Temperature1");
    plcTempTag->setText(1, "25.5°C");
    plcTempTag->setText(2, tr("Good"));
    plcTempTag->setText(3, "2024-01-18 12:00:00");

    QTreeWidgetItem *plcPressureTag = new QTreeWidgetItem(plcGroup);
    plcPressureTag->setText(0, "PLC1.Pressure1");
    plcPressureTag->setText(1, "1.2 MPa");
    plcPressureTag->setText(2, tr("Good"));
    plcPressureTag->setText(3, "2024-01-18 12:00:00");

    QTreeWidgetItem *plcFlowTag = new QTreeWidgetItem(plcGroup);
    plcFlowTag->setText(0, "PLC1.Flow1");
    plcFlowTag->setText(1, "45.8 m³/h");
    plcFlowTag->setText(2, tr("Good"));
    plcFlowTag->setText(3, "2024-01-18 12:00:00");

    // 添加DCS数据源示例
    QTreeWidgetItem *dcsGroup = new QTreeWidgetItem(m_dataPointPanel);
    dcsGroup->setText(0, "DCS1 - OPC UA");
    dcsGroup->setExpanded(true);

    QTreeWidgetItem *dcsTempTag = new QTreeWidgetItem(dcsGroup);
    dcsTempTag->setText(0, "DCS1.Reactor.Temperature");
    dcsTempTag->setText(1, "85.2°C");
    dcsTempTag->setText(2, tr("Good"));
    dcsTempTag->setText(3, "2024-01-18 12:00:01");

    QTreeWidgetItem *dcsLevelTag = new QTreeWidgetItem(dcsGroup);
    dcsLevelTag->setText(0, "DCS1.Tank.Level");
    dcsLevelTag->setText(1, "75.5%");
    dcsLevelTag->setText(2, tr("Good"));
    dcsLevelTag->setText(3, "2024-01-18 12:00:01");

    QTreeWidgetItem *dcsPressureTag = new QTreeWidgetItem(dcsGroup);
    dcsPressureTag->setText(0, "DCS1.Reactor.Pressure");
    dcsPressureTag->setText(1, "2.5 MPa");
    dcsPressureTag->setText(2, tr("Good"));
    dcsPressureTag->setText(3, "2024-01-18 12:00:01");

    // 添加第二个PLC数据源
    QTreeWidgetItem *plc2Group = new QTreeWidgetItem(m_dataPointPanel);
    plc2Group->setText(0, "PLC2 - Ethernet/IP");
    plc2Group->setExpanded(true);

    QTreeWidgetItem *plc2MotorTag = new QTreeWidgetItem(plc2Group);
    plc2MotorTag->setText(0, "PLC2.Motor1.Speed");
    plc2MotorTag->setText(1, "1450 rpm");
    plc2MotorTag->setText(2, tr("Good"));
    plc2MotorTag->setText(3, "2024-01-18 12:00:02");

    QTreeWidgetItem *plc2ValveTag = new QTreeWidgetItem(plc2Group);
    plc2ValveTag->setText(0, "PLC2.Valve1.Position");
    plc2ValveTag->setText(1, "65%");
    plc2ValveTag->setText(2, tr("Good"));
    plc2ValveTag->setText(3, "2024-01-18 12:00:02");
    // 连接数据点双击事件（用于绑定到选中元素）
    connect(m_dataPointPanel, &QTreeWidget::itemDoubleClicked,
            [this](QTreeWidgetItem *item, int column)
            {
                if (item->parent() && !m_selectedElements.isEmpty())
                {
                    // 绑定数据点到选中元素
                    QString tagName = item->text(0);
                    GraphicElement *element = m_selectedElements.first();
                    element->setDataSource(tagName);
                    updatePropertyPanel();
                    m_projectModified = true;
                }
            });
}

void HMIDesigner::setupProjectTreePanel()
{
    // 创建项目树面板停靠窗口
    m_projectTreeDock = new QDockWidget(tr("Project Tree"), this);
    m_projectTreePanel = new QTreeWidget();
    m_projectTreePanel->setHeaderLabel(tr("Project Structure"));
    m_projectTreeDock->setWidget(m_projectTreePanel);

    // 创建项目根节点
    QTreeWidgetItem *projectRoot = new QTreeWidgetItem(m_projectTreePanel);
    projectRoot->setText(0, tr("SCADA Project"));
    projectRoot->setExpanded(true);
    projectRoot->setIcon(0, style()->standardIcon(QStyle::SP_DirIcon));

    // 创建画面分组
    QTreeWidgetItem *pagesGroup = new QTreeWidgetItem(projectRoot);
    pagesGroup->setText(0, tr("Pages"));
    pagesGroup->setExpanded(true);
    pagesGroup->setIcon(0, style()->standardIcon(QStyle::SP_DirOpenIcon));

    // 添加示例画面
    QTreeWidgetItem *mainPage = new QTreeWidgetItem(pagesGroup);
    mainPage->setText(0, tr("Main Page"));
    mainPage->setIcon(0, style()->standardIcon(QStyle::SP_FileIcon));

    QTreeWidgetItem *overviewPage = new QTreeWidgetItem(pagesGroup);
    overviewPage->setText(0, tr("Process Overview"));
    overviewPage->setIcon(0, style()->standardIcon(QStyle::SP_FileIcon));
    QTreeWidgetItem *alarmPage = new QTreeWidgetItem(pagesGroup);
    alarmPage->setText(0, tr("Alarm Page"));
    alarmPage->setIcon(0, style()->standardIcon(QStyle::SP_FileIcon));

    QTreeWidgetItem *trendPage = new QTreeWidgetItem(pagesGroup);
    trendPage->setText(0, tr("Trend Page"));
    trendPage->setIcon(0, style()->standardIcon(QStyle::SP_FileIcon));

    // 创建数据源分组
    QTreeWidgetItem *dataSourceGroup = new QTreeWidgetItem(projectRoot);
    dataSourceGroup->setText(0, "数据源");
    dataSourceGroup->setExpanded(true);
    dataSourceGroup->setIcon(0, style()->standardIcon(QStyle::SP_DirOpenIcon));

    // 添加示例数据源
    QTreeWidgetItem *plcDataSource = new QTreeWidgetItem(dataSourceGroup);
    plcDataSource->setText(0, "PLC1 (Modbus TCP)");
    plcDataSource->setIcon(0, style()->standardIcon(QStyle::SP_ComputerIcon));

    QTreeWidgetItem *dcsDataSource = new QTreeWidgetItem(dataSourceGroup);
    dcsDataSource->setText(0, "DCS1 (OPC UA)");
    dcsDataSource->setIcon(0, style()->standardIcon(QStyle::SP_ComputerIcon));

    QTreeWidgetItem *plc2DataSource = new QTreeWidgetItem(dataSourceGroup);
    plc2DataSource->setText(0, "PLC2 (Ethernet/IP)");
    plc2DataSource->setIcon(0, style()->standardIcon(QStyle::SP_ComputerIcon));

    // 创建变量分组
    QTreeWidgetItem *variablesGroup = new QTreeWidgetItem(projectRoot);
    variablesGroup->setText(0, "变量");
    variablesGroup->setExpanded(true);
    variablesGroup->setIcon(0, style()->standardIcon(QStyle::SP_DirOpenIcon));

    // 添加示例变量
    QTreeWidgetItem *globalVars = new QTreeWidgetItem(variablesGroup);
    globalVars->setText(0, "全局变量");
    globalVars->setIcon(0, style()->standardIcon(QStyle::SP_FileDialogDetailedView));

    QTreeWidgetItem *localVars = new QTreeWidgetItem(variablesGroup);
    localVars->setText(0, "局部变量");
    localVars->setIcon(0, style()->standardIcon(QStyle::SP_FileDialogDetailedView));

    // 创建报警分组
    QTreeWidgetItem *alarmsGroup = new QTreeWidgetItem(projectRoot);
    alarmsGroup->setText(0, "报警");
    alarmsGroup->setExpanded(true);
    alarmsGroup->setIcon(0, style()->standardIcon(QStyle::SP_DirOpenIcon));

    // 添加示例报警
    QTreeWidgetItem *highAlarms = new QTreeWidgetItem(alarmsGroup);
    highAlarms->setText(0, "高报警");
    highAlarms->setIcon(0, style()->standardIcon(QStyle::SP_MessageBoxWarning));

    QTreeWidgetItem *lowAlarms = new QTreeWidgetItem(alarmsGroup);
    lowAlarms->setText(0, "低报警");
    lowAlarms->setIcon(0, style()->standardIcon(QStyle::SP_MessageBoxWarning));

    // 创建脚本分组
    QTreeWidgetItem *scriptsGroup = new QTreeWidgetItem(projectRoot);
    scriptsGroup->setText(0, "脚本");
    scriptsGroup->setExpanded(true);
    scriptsGroup->setIcon(0, style()->standardIcon(QStyle::SP_DirOpenIcon));

    // 添加示例脚本
    QTreeWidgetItem *initScript = new QTreeWidgetItem(scriptsGroup);
    initScript->setText(0, "初始化脚本");
    initScript->setIcon(0, style()->standardIcon(QStyle::SP_FileIcon));

    QTreeWidgetItem *calcScript = new QTreeWidgetItem(scriptsGroup);
    calcScript->setText(0, "计算脚本");
    calcScript->setIcon(0, style()->standardIcon(QStyle::SP_FileIcon));

    // 创建资源分组
    QTreeWidgetItem *resourcesGroup = new QTreeWidgetItem(projectRoot);
    resourcesGroup->setText(0, "资源");
    resourcesGroup->setExpanded(true);
    resourcesGroup->setIcon(0, style()->standardIcon(QStyle::SP_DirOpenIcon));

    // 添加示例资源
    QTreeWidgetItem *imagesGroup = new QTreeWidgetItem(resourcesGroup);
    imagesGroup->setText(0, "图片");
    imagesGroup->setIcon(0, style()->standardIcon(QStyle::SP_DirOpenIcon));

    QTreeWidgetItem *soundsGroup = new QTreeWidgetItem(resourcesGroup);
    soundsGroup->setText(0, "声音");
    soundsGroup->setIcon(0, style()->standardIcon(QStyle::SP_DirOpenIcon));

    QTreeWidgetItem *fontsGroup = new QTreeWidgetItem(resourcesGroup);
    fontsGroup->setText(0, "字体");
    fontsGroup->setIcon(0, style()->standardIcon(QStyle::SP_DirOpenIcon));

    // 连接项目树双击事件
    connect(m_projectTreePanel, &QTreeWidget::itemDoubleClicked,
            [this](QTreeWidgetItem *item, int column)
            {
                QString itemText = item->text(0);
                if (item->parent() && item->parent()->text(0) == "画面")
                {
                    // 双击画面项时，显示该画面的编辑界面
                    showStatusMessage(QString("正在编辑画面: %1").arg(itemText), 2000);
                    // TODO: 实现画面切换逻辑
                }
                else if (item->parent() && item->parent()->text(0) == "数据源")
                {
                    // 双击数据源时，显示数据源配置
                    showStatusMessage(QString("配置数据源: %1").arg(itemText), 2000);
                    // TODO: 实现数据源配置对话框
                }
                else if (item->parent() && item->parent()->text(0) == "脚本")
                {
                    // 双击脚本时，打开脚本编辑器
                    showStatusMessage(QString("编辑脚本: %1").arg(itemText), 2000);
                    // TODO: 实现脚本编辑器
                }
            });

    // 连接右键菜单事件
    m_projectTreePanel->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_projectTreePanel, &QTreeWidget::customContextMenuRequested,
            [this](const QPoint &pos)
            {
                QTreeWidgetItem *item = m_projectTreePanel->itemAt(pos);
                if (item)
                {
                    QMenu contextMenu;
                    QString itemText = item->text(0);
                    if (item->parent() && item->parent()->text(0) == "画面")
                    {
                        contextMenu.addAction("打开画面", [this, itemText]()
                                              { showStatusMessage(QString("打开画面: %1").arg(itemText), 2000); });
                        contextMenu.addAction("复制画面", [this, itemText]()
                                              { showStatusMessage(QString("复制画面: %1").arg(itemText), 2000); });
                        contextMenu.addAction("删除画面", [this, itemText]()
                                              { showStatusMessage(QString("删除画面: %1").arg(itemText), 2000); });
                        contextMenu.addAction("画面属性", [this, itemText]()
                                              { showStatusMessage(QString("配置画面属性: %1").arg(itemText), 2000); });
                    }
                    else if (itemText == "画面")
                    {
                        contextMenu.addAction("新建画面", [this]()
                                              { showStatusMessage("新建画面", 2000); });
                    }
                    else if (itemText == "数据源")
                    {
                        contextMenu.addAction("新建数据源", [this]()
                                              { showStatusMessage("新建数据源", 2000); });
                    }

                    if (!contextMenu.isEmpty())
                    {
                        contextMenu.exec(m_projectTreePanel->mapToGlobal(pos));
                    }
                }
            });

    qDebug() << "Project tree panel setup completed";
}

void HMIDesigner::createActions()
{
    // 撤销栈已在setupUI()中初始化，这里不需要重新创建

    // 设置快捷键
    // TODO: 添加快捷键绑定
}

void HMIDesigner::connectSignals()
{
    connect(m_scene, &QGraphicsScene::selectionChanged,
            this, &HMIDesigner::onElementSelectionChanged);
    connect(m_scene, &QGraphicsScene::changed,
            this, &HMIDesigner::onSceneChanged);
    connect(m_view, &DesignerGraphicsView::elementDropped,
            this, &HMIDesigner::onElementDropped);
    connect(m_view, &DesignerGraphicsView::sceneClicked,
            this, &HMIDesigner::onSceneClicked); // 连接场景点击信号

    // 连接Delete键删除功能
    connect(m_view, &DesignerGraphicsView::deleteKeyPressed,
            this, &HMIDesigner::deleteSelectedElements);

    // 连接选择变化信号
    connect(m_view, &DesignerGraphicsView::selectionChanged,
            this, &HMIDesigner::onElementSelectionChanged);
    // 连接全选信号
    connect(m_view, &DesignerGraphicsView::selectAllRequested,
            this, &HMIDesigner::onSelectAll); // 连接鼠标位置追踪信号
    connect(m_view, &DesignerGraphicsView::mousePositionChanged,
            this, &HMIDesigner::updateCoordinatesDisplay);
    // 连接拖拽移动信号
    connect(m_view, &DesignerGraphicsView::elementsDragStarted,
            this, &HMIDesigner::onElementsDragStarted);
    connect(m_view, &DesignerGraphicsView::elementsDragFinished,
            this, &HMIDesigner::onElementsDragFinished);

    // 连接键盘移动信号
    connect(m_view, &DesignerGraphicsView::keyboardMoveRequested,
            this, &HMIDesigner::onKeyboardMoveRequested);
}

GraphicElement *HMIDesigner::createGraphicElement(ElementType type)
{
    // 现在两个枚举顺序一致，可以直接转换
    GraphicElement::ElementType gType = static_cast<GraphicElement::ElementType>(type);
    GraphicElement *element = new GraphicElement(gType);

    // 连接删除请求信号
    connect(element, &GraphicElement::deleteRequested, this, [this, element]()
            {
        // 选中要删除的元素
        m_scene->clearSelection();
        element->setSelected(true);
        m_selectedElements.clear();
        m_selectedElements.append(element);
        
        // 删除选中的元素
        deleteSelectedElements(); });

    return element;
}

void HMIDesigner::selectElement(GraphicElement *element)
{
    if (element)
    {
        element->setSelected(true);
        if (!m_selectedElements.contains(element))
        {
            m_selectedElements.append(element);
        }
        emit elementSelected(element);
    }
}

void HMIDesigner::onElementSelectionChanged()
{
    qDebug() << "HMIDesigner: Selection changed, creating element:" << m_isCreatingElement;

    QList<QGraphicsItem *> selectedItems = m_scene->selectedItems();
    if (!selectedItems.isEmpty())
    {
        GraphicElement *element = qgraphicsitem_cast<GraphicElement *>(selectedItems.first());
        if (element && m_propertiesPanel)
        {
            qDebug() << "HMIDesigner: Setting element to properties panel, element pos:" << element->pos();
            m_propertiesPanel->setCurrentElement(element);
        }
    }
    else
    {
        if (m_propertiesPanel)
        {
            m_propertiesPanel->clearProperties();
        }
    }
}

void HMIDesigner::onPropertyChanged(const QString &property, const QVariant &value)
{
    // 应用属性变化到选中的元素
    for (GraphicElement *element : m_selectedElements)
    {
        element->setProperty(property, value);
    }

    emit propertyChanged(property, value);
    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::onSceneChanged()
{
    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::onToolboxItemClicked()
{
    QTreeWidgetItem *item = m_toolbox->currentItem();
    if (item && item->parent())
    { // 确保是子项而不是组
        int typeInt = item->data(0, Qt::UserRole).toInt();
        ElementType type = static_cast<ElementType>(typeInt);

        // 获取工具信息
        QString toolName = item->text(0);
        QIcon toolIcon = item->icon(0);

        qDebug() << "Toolbox item clicked:" << toolName << "Type:" << typeInt;

        // 设置视图为拖拽模式，等待用户在画布上点击位置
        if (m_view)
        {
            m_view->setCursor(Qt::CrossCursor);
            // 存储当前选择的工具类型
            m_currentToolType = type;
            m_isToolSelected = true;

            qDebug() << "Tool selection mode activated. Current tool type:" << static_cast<int>(type);

            // 显示状态提示
            showStatusMessage(QString("选择了工具：%1，请在画布上点击放置位置").arg(toolName), 3000);
        }
    }
}

void HMIDesigner::onSceneClicked(const QPointF &position)
{
    qDebug() << "Scene clicked at position:" << position << "Tool selected:" << m_isToolSelected;

    if (m_isToolSelected)
    {
        // 用户点击了画布，在指定位置放置选择的工具
        qDebug() << "About to add element at position:" << position;
        qDebug() << "Scene rect before adding:" << m_scene->sceneRect();
        qDebug() << "Scene items count before adding:" << m_scene->items().count();

        addElement(m_currentToolType, position);

        qDebug() << "Scene items count after adding:" << m_scene->items().count();

        // 重置工具选择状态
        m_isToolSelected = false;
        if (m_view)
        {
            m_view->setCursor(Qt::ArrowCursor);
            // 重置为正常的框选模式，保持拖拽功能
            m_view->setDragMode(QGraphicsView::RubberBandDrag);
        }

        // 清除工具箱选择状态
        if (m_toolbox)
        {
            m_toolbox->clearSelection();
        }

        showStatusMessage("工具已放置", 1000);
        qDebug() << "Tool placed at position:" << position;

        // 确保视图滚动到新创建的元素位置
        if (m_view && m_scene->items().count() > 0)
        {
            // 获取最新创建的元素（应该是最后添加的）
            QList<QGraphicsItem *> items = m_scene->items();
            if (!items.isEmpty())
            {
                QGraphicsItem *lastItem = items.first(); // Qt场景按添加顺序反序排列
                m_view->centerOn(lastItem);
                qDebug() << "Centered view on new element at:" << lastItem->pos();
            }
        }
    }
    else
    {
        // 非工具选择模式下的点击处理
        qDebug() << "Non-tool click - clearing selection and updating property panel";
    }
}

void HMIDesigner::updatePropertyPanel()
{
    // 清空属性表
    m_propertyBrowser->setRowCount(0);

    if (m_selectedElements.isEmpty())
    {
        return;
    }

    // 获取第一个选中元素的属性（多选时显示第一个）
    GraphicElement *element = m_selectedElements.first();
    QVariantMap properties = element->properties();

    // 添加基本属性
    int row = 0;

    // 名称
    m_propertyBrowser->insertRow(row);
    m_propertyBrowser->setItem(row, 0, new QTableWidgetItem("Name"));
    m_propertyBrowser->setItem(row, 1, new QTableWidgetItem(element->name()));
    row++;

    // 位置
    QPointF pos = element->pos();
    m_propertyBrowser->insertRow(row);
    m_propertyBrowser->setItem(row, 0, new QTableWidgetItem("X"));
    m_propertyBrowser->setItem(row, 1, new QTableWidgetItem(QString::number(pos.x())));
    row++;

    m_propertyBrowser->insertRow(row);
    m_propertyBrowser->setItem(row, 0, new QTableWidgetItem("Y"));
    m_propertyBrowser->setItem(row, 1, new QTableWidgetItem(QString::number(pos.y())));
    row++;

    // 大小
    QRectF rect = element->boundingRect();
    m_propertyBrowser->insertRow(row);
    m_propertyBrowser->setItem(row, 0, new QTableWidgetItem("Width"));
    m_propertyBrowser->setItem(row, 1, new QTableWidgetItem(QString::number(rect.width())));
    row++;

    m_propertyBrowser->insertRow(row);
    m_propertyBrowser->setItem(row, 0, new QTableWidgetItem("Height"));
    m_propertyBrowser->setItem(row, 1, new QTableWidgetItem(QString::number(rect.height())));
    row++;

    // 数据源
    m_propertyBrowser->insertRow(row);
    m_propertyBrowser->setItem(row, 0, new QTableWidgetItem("Data Source"));
    m_propertyBrowser->setItem(row, 1, new QTableWidgetItem(element->dataSource()));
    row++;

    // 添加自定义属性
    for (auto it = properties.begin(); it != properties.end(); ++it)
    {
        m_propertyBrowser->insertRow(row);
        m_propertyBrowser->setItem(row, 0, new QTableWidgetItem(it.key()));
        m_propertyBrowser->setItem(row, 1, new QTableWidgetItem(it.value().toString()));
        row++;
    }
}

// 对齐操作实现
void HMIDesigner::alignLeft()
{
    if (m_selectedElements.size() < 2)
        return;

    // 保存旧位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    }

    // 创建对齐命令
    alignElements(m_selectedElements, oldPositions, 0); // 0 = 左对齐

    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::alignRight()
{
    if (m_selectedElements.size() < 2)
        return;

    // 保存旧位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    }

    // 创建对齐命令
    alignElements(m_selectedElements, oldPositions, 1); // 1 = 右对齐

    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::alignTop()
{
    if (m_selectedElements.size() < 2)
        return;

    // 保存旧位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    }

    // 创建对齐命令
    alignElements(m_selectedElements, oldPositions, 2); // 2 = 上对齐

    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::alignBottom()
{
    if (m_selectedElements.size() < 2)
        return;

    // 保存旧位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    }

    // 创建对齐命令
    alignElements(m_selectedElements, oldPositions, 3); // 3 = 下对齐

    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::alignHCenter()
{
    if (m_selectedElements.size() < 2)
        return;

    // 保存旧位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    }

    // 创建对齐命令
    alignElements(m_selectedElements, oldPositions, 4); // 4 = 水平居中

    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::alignVCenter()
{
    if (m_selectedElements.size() < 2)
        return;

    // 保存旧位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    }

    // 创建对齐命令
    alignElements(m_selectedElements, oldPositions, 5); // 5 = 垂直居中

    m_projectModified = true;
    emit projectChanged();
}

// 层级操作实现
void HMIDesigner::bringToFront()
{
    for (GraphicElement *element : m_selectedElements)
    {
        element->setZValue(element->zValue() + 1);
    }

    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::sendToBack()
{
    for (GraphicElement *element : m_selectedElements)
    {
        element->setZValue(element->zValue() - 1);
    }

    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::bringForward()
{
    for (GraphicElement *element : m_selectedElements)
    {
        element->setZValue(element->zValue() + 0.1);
    }

    m_projectModified = true;
    emit projectChanged();
}

void HMIDesigner::sendBackward()
{
    for (GraphicElement *element : m_selectedElements)
    {
        element->setZValue(element->zValue() - 0.1);
    }

    m_projectModified = true;
    emit projectChanged();
}

// 分布操作实现
void HMIDesigner::distributeHorizontally()
{
    if (m_selectedElements.size() < 3)
        return;

    // 记录当前位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    }

    // 执行分布命令
    distributeElements(m_selectedElements, oldPositions, static_cast<int>(DistributeCommand::DistributeHorizontally));
}

void HMIDesigner::distributeVertically()
{
    if (m_selectedElements.size() < 3)
        return;

    // 记录当前位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    }

    // 执行分布命令
    distributeElements(m_selectedElements, oldPositions, static_cast<int>(DistributeCommand::DistributeVertically));
}

void HMIDesigner::distributeHSpacing()
{
    if (m_selectedElements.size() < 3)
        return;

    // 记录当前位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    }

    // 执行分布命令
    distributeElements(m_selectedElements, oldPositions, static_cast<int>(DistributeCommand::DistributeHSpacing));
}

void HMIDesigner::distributeVSpacing()
{
    if (m_selectedElements.size() < 3)
        return;

    // 记录当前位置
    QList<QPointF> oldPositions;
    for (GraphicElement *element : m_selectedElements)
    {
        oldPositions.append(element->pos());
    } // 执行分布命令
    distributeElements(m_selectedElements, oldPositions, static_cast<int>(DistributeCommand::DistributeVSpacing));
}

// 坐标显示槽函数实现
void HMIDesigner::updateCoordinatesDisplay(const QPointF &position)
{
    if (m_coordinatesLabel)
    {
        m_coordinatesLabel->setText(QString("X: %1, Y: %2")
                                        .arg(static_cast<int>(position.x()))
                                        .arg(static_cast<int>(position.y())));
    }
}

void HMIDesigner::updateSelectionInfo()
{
    if (!m_selectionInfoLabel)
        return;

    int selectedCount = m_selectedElements.size();
    if (selectedCount == 0)
    {
        m_selectionInfoLabel->setText("No selection");
    }
    else if (selectedCount == 1)
    {
        GraphicElement *element = m_selectedElements.first();
        m_selectionInfoLabel->setText(QString("1 element selected (W:%1, H:%2)")
                                          .arg(static_cast<int>(element->boundingRect().width()))
                                          .arg(static_cast<int>(element->boundingRect().height())));
    }
    else
    {
        m_selectionInfoLabel->setText(QString("%1 elements selected").arg(selectedCount));
    }
}

// 添加所有缺失的槽函数实现
void HMIDesigner::onNewProject()
{
    if (newProject())
    {
        emit projectChanged();
    }
}

void HMIDesigner::onOpenProject()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open Project"), QString(), tr("SCADA Project Files (*.scada)"));
    if (!fileName.isEmpty() && openProject(fileName))
    {
        emit projectChanged();
    }
}

void HMIDesigner::onSaveProject()
{
    if (saveProject())
    {
        emit projectChanged();
    }
}

void HMIDesigner::onSaveAsProject()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Project As"), QString(), tr("SCADA Project Files (*.scada)"));
    if (!fileName.isEmpty() && saveProjectAs(fileName))
    {
        emit projectChanged();
    }
}

void HMIDesigner::onCloseProject()
{
    closeProject();
}

void HMIDesigner::onExitApplication()
{
    if (m_mainWindow)
        m_mainWindow->close();
}

void HMIDesigner::onUndo()
{
    qDebug() << "onUndo() called";
    qDebug() << "Undo stack valid:" << (m_undoStack != nullptr);
    if (m_undoStack)
    {
        qDebug() << "Can undo:" << m_undoStack->canUndo();
        qDebug() << "Stack count:" << m_undoStack->count();
    }

    if (m_undoStack && m_undoStack->canUndo())
    {
        qDebug() << "Executing undo...";
        m_undoStack->undo();
        qDebug() << "Undo executed successfully";
    }
    else
    {
        qDebug() << "Cannot undo - no commands available or stack is null";
    }
}

void HMIDesigner::onRedo()
{
    qDebug() << "onRedo() called";
    qDebug() << "Undo stack valid:" << (m_undoStack != nullptr);
    if (m_undoStack)
    {
        qDebug() << "Can redo:" << m_undoStack->canRedo();
        qDebug() << "Stack count:" << m_undoStack->count();
    }

    if (m_undoStack && m_undoStack->canRedo())
    {
        qDebug() << "Executing redo...";
        m_undoStack->redo();
        qDebug() << "Redo executed successfully";
    }
    else
    {
        qDebug() << "Cannot redo - no commands available or stack is null";
    }
}

void HMIDesigner::onCut()
{
    copySelectedElements();
    deleteSelectedElements();
}

void HMIDesigner::onCopy()
{
    copySelectedElements();
}

void HMIDesigner::onPaste()
{
    pasteElements();
}

void HMIDesigner::onDelete()
{
    deleteSelectedElements();
}

void HMIDesigner::onSelectAll()
{
    if (m_scene)
    {
        m_scene->clearSelection();
        for (QGraphicsItem *item : m_scene->items())
        {
            item->setSelected(true);
        }
    }
}

void HMIDesigner::onZoomIn()
{
    if (m_view)
        m_view->zoomIn();
}

void HMIDesigner::onZoomOut()
{
    if (m_view)
        m_view->zoomOut();
}

void HMIDesigner::onZoomFit()
{
    if (m_view)
        m_view->zoomFit();
}

void HMIDesigner::onZoomActual()
{
    if (m_view)
        m_view->zoomActual();
}

void HMIDesigner::onToggleGrid()
{
    m_showGrid = !m_showGrid;
    if (m_view)
        m_view->setShowGrid(m_showGrid);
}

void HMIDesigner::onToggleSnap()
{
    m_snapToGrid = !m_snapToGrid;
    if (m_view)
        m_view->setSnapToGrid(m_snapToGrid);
}

void HMIDesigner::onGridSettings()
{
    bool ok;
    int size = QInputDialog::getInt(this, tr("Grid Settings"), tr("Grid Size:"), m_gridSize, 5, 100, 1, &ok);
    if (ok)
        setGridSize(size);
}

void HMIDesigner::onLanguageChanged()
{
    qDebug() << "Language changed";
}

void HMIDesigner::onSwitchToEnglish()
{
    m_currentLanguage = "en_US";
    onLanguageChanged();
}

void HMIDesigner::onSwitchToChinese()
{
    m_currentLanguage = "zh_CN";
    onLanguageChanged();
}

void HMIDesigner::onElementDropped(int elementType, const QPointF &position)
{
    if (m_scene)
    {
        ElementType type = static_cast<ElementType>(elementType);
        // 使用Command模式创建元素
        GraphicElement::ElementType gType = static_cast<GraphicElement::ElementType>(type);
        createElementCommand(gType, position);
        qDebug() << "Element dropped and creation command executed for type:" << elementType << "at position:" << position;
    }
}

void HMIDesigner::initializeDefaultDataSources()
{
    qDebug() << "Initializing default data sources";
}

// 撤销/重做系统实现
void HMIDesigner::executeCommand(QUndoCommand *command)
{
    if (m_undoStack && command)
    {
        qDebug() << "Executing command:" << command->text();
        m_undoStack->push(command);
        qDebug() << "Command executed. Stack count:" << m_undoStack->count();
        qDebug() << "Can undo:" << m_undoStack->canUndo() << "Can redo:" << m_undoStack->canRedo();

        if (m_undoStack->canUndo())
        {
            qDebug() << "Undo text:" << m_undoStack->undoText();
        }
        if (m_undoStack->canRedo())
        {
            qDebug() << "Redo text:" << m_undoStack->redoText();
        }
    }
    else
    {
        qDebug() << "Cannot execute command - m_undoStack:" << (m_undoStack ? "valid" : "null")
                 << "command:" << (command ? "valid" : "null");
        if (command)
        {
            qDebug() << "Command text:" << command->text();
        }
    }
}

void HMIDesigner::moveElements(const QList<GraphicElement *> &elements, const QList<QPointF> &oldPositions, const QList<QPointF> &newPositions)
{
    if (elements.size() != oldPositions.size() || elements.size() != newPositions.size())
    {
        qWarning() << "Elements and positions lists size mismatch";
        return;
    }

    MoveCommand *command = new MoveCommand(this, elements, oldPositions, newPositions);
    executeCommand(command);
}

void HMIDesigner::alignElements(const QList<GraphicElement *> &elements, const QList<QPointF> &oldPositions, int alignType)
{
    if (elements.isEmpty())
        return;

    AlignCommand *command = new AlignCommand(this, elements, oldPositions, alignType);
    executeCommand(command);
}

void HMIDesigner::deleteElements(const QList<GraphicElement *> &elements)
{
    if (elements.isEmpty())
        return;

    DeleteCommand *command = new DeleteCommand(this, elements);
    executeCommand(command);
}

void HMIDesigner::createElementCommand(GraphicElement::ElementType type, const QPointF &position)
{
    CreateCommand *command = new CreateCommand(this, type, position);
    executeCommand(command);
}

void HMIDesigner::dragMoveElements(const QList<GraphicElement *> &elements, const QList<QPointF> &startPositions, const QList<QPointF> &endPositions)
{
    if (elements.isEmpty())
        return;

    DragMoveCommand *command = new DragMoveCommand(this, elements, startPositions, endPositions);
    executeCommand(command);
}

void HMIDesigner::onElementsDragStarted(const QList<quintptr> &itemIds, const QMap<quintptr, QPointF> &startPositions)
{
    // 拖拽开始时的处理，目前暂时只记录日志
    qDebug() << "Drag started for" << itemIds.size() << "items";
}

void HMIDesigner::onElementsDragFinished(const QList<quintptr> &itemIds,
                                         const QMap<quintptr, QPointF> &startPositions,
                                         const QMap<quintptr, QPointF> &endPositions)
{
    if (itemIds.isEmpty())
        return;

    // 转换quintptr为GraphicElement*
    QList<GraphicElement *> elements;
    QList<QPointF> startPosList;
    QList<QPointF> endPosList;

    for (quintptr itemId : itemIds)
    {
        QGraphicsItem *item = reinterpret_cast<QGraphicsItem *>(itemId);
        GraphicElement *element = qgraphicsitem_cast<GraphicElement *>(item);
        if (element && startPositions.contains(itemId) && endPositions.contains(itemId))
        {
            elements.append(element);
            startPosList.append(startPositions[itemId]);
            endPosList.append(endPositions[itemId]);
        }
    }

    if (!elements.isEmpty())
    {
        dragMoveElements(elements, startPosList, endPosList);
        qDebug() << "Drag finished for" << elements.size() << "graphic elements";
    }
}

void HMIDesigner::distributeElements(const QList<GraphicElement *> &elements, const QList<QPointF> &oldPositions, int distributeType)
{
    if (elements.isEmpty())
        return;

    DistributeCommand::DistributeType type = static_cast<DistributeCommand::DistributeType>(distributeType);
    DistributeCommand *command = new DistributeCommand(this, elements, oldPositions, type);
    executeCommand(command);
}

void HMIDesigner::keyboardMoveElements(const QList<GraphicElement *> &elements, const QPointF &offset)
{
    if (elements.isEmpty() || offset.isNull())
        return;

    KeyboardMoveCommand *command = new KeyboardMoveCommand(this, elements, offset);
    executeCommand(command);
}

void HMIDesigner::onKeyboardMoveRequested(const QList<quintptr> &itemIds, const QPointF &offset)
{
    if (itemIds.isEmpty() || offset.isNull())
        return;

    // 转换quintptr为GraphicElement*
    QList<GraphicElement *> elements;
    for (quintptr itemId : itemIds)
    {
        QGraphicsItem *item = reinterpret_cast<QGraphicsItem *>(itemId);
        GraphicElement *element = qgraphicsitem_cast<GraphicElement *>(item);
        if (element)
        {
            elements.append(element);
        }
    }

    if (!elements.isEmpty())
    {
        keyboardMoveElements(elements, offset);
        qDebug() << "Keyboard move requested for" << elements.size() << "graphic elements";
    }
}

void HMIDesigner::updateSelectedElementPosition(int x, int y)
{
    auto selectedItems = m_scene->selectedItems();
    if (selectedItems.isEmpty())
        return;

    for (auto item : selectedItems)
    {
        if (auto element = qgraphicsitem_cast<GraphicElement *>(item))
        {
            QPointF currentPos = element->pos();
            QPointF newPos = currentPos;

            if (x >= 0)
                newPos.setX(x);
            if (y >= 0)
                newPos.setY(y);

            element->setPos(newPos);
        }
    }
}

void HMIDesigner::updateSelectedElementSize(int width, int height)
{
    auto selectedItems = m_scene->selectedItems();
    if (selectedItems.isEmpty())
        return;

    for (auto item : selectedItems)
    {
        if (auto element = qgraphicsitem_cast<GraphicElement *>(item))
        {
            QSizeF currentSize = element->getSize();
            QSizeF newSize = currentSize;

            if (width > 0)
                newSize.setWidth(width);
            if (height > 0)
                newSize.setHeight(height);

            element->setSize(newSize);
        }
    }
}