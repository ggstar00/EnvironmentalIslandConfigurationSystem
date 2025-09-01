#ifndef HMI_DESIGNER_H
#define HMI_DESIGNER_H

#include <QWidget>
#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsItem>
#include <QDockWidget>
#include <QTreeWidget>
#include <QTableWidget>
#include <QVariantMap>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>
#include <QUndoStack>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QLabel>
#include <QSpinBox>
#include <QComboBox>
#include <memory>

#include "core/CommonTypes.h"
#include "GraphicElement.h"
#include "ToolboxWidget.h"
#include "DesignerGraphicsView.h"
#include "DevicePropertiesPanel.h"

// 前向声明
class ProjectManager;
class Project;

// 图形元素类型
enum class ElementType
{
    Button,
    Label,
    LineEdit,
    Slider,
    ProgressBar,
    Gauge,
    Chart,
    Trend,
    Tank,
    Pipe,
    Valve,
    Motor,
    Pump,
    Indicator,
    Image,
    Rectangle,
    Circle,
    Line,
    Polygon,
    Group,
    Custom
};

// 动画类型
enum class AnimationType
{
    None,
    Rotation,
    Scaling,
    Translation,
    ColorChange,
    Blinking,
    ValueBased
};

// 数据绑定类型
enum class BindingType
{
    Static,     // 静态值
    DataPoint,  // 数据点绑定
    Expression, // 表达式计算
    Script      // 脚本计算
};

// 数据绑定配置
struct DataBinding
{
    BindingType type;
    QString source;         // 数据源（标签名、表达式、脚本等）
    QString property;       // 绑定的属性名
    QVariant defaultValue;  // 默认值
    QString format;         // 格式化字符串
    double minValue;        // 最小值
    double maxValue;        // 最大值
    QVariantMap transforms; // 数据转换配置
};

// 动画配置
struct AnimationConfig
{
    AnimationType type;
    QString triggerProperty; // 触发属性
    QVariant triggerValue;   // 触发值
    int duration;            // 动画时长(ms)
    QString easingCurve;     // 缓动曲线
    QVariantMap parameters;  // 动画参数
};

// 组态设计器主窗口
class HMIDesigner : public QWidget
{
    Q_OBJECT

public:
    explicit HMIDesigner(QWidget *parent = nullptr);
    ~HMIDesigner();
    // 设置主窗口引用，用于菜单栏、工具栏、状态栏操作
    void setMainWindow(QMainWindow *mainWindow);

    // 状态栏消息显示
    void showStatusMessage(const QString &message, int timeout = 0);

    // 项目管理
    bool newProject();
    bool openProject(const QString &filePath = QString());
    bool saveProject();
    bool saveProjectAs(const QString &filePath = QString());
    void closeProject();

    // 项目状态
    QString currentProjectPath() const { return m_projectFilePath; }
    bool hasUnsavedChanges() const { return m_projectModified; }

    // 数据源管理
    void addDataSource(const DataSourceConfig &config);
    void removeDataSource(const QString &name);
    QList<DataSourceConfig> getDataSources() const;
    DataSourceConfig getDataSource(const QString &name) const; // 画布操作
    void addElement(ElementType type, const QPointF &position = QPointF());
    void deleteSelectedElements();
    void copySelectedElements();
    void pasteElements();
    void groupSelectedElements();
    void ungroupSelectedElements();

    // 画布属性
    void setCanvasSize(const QSize &size);
    QSize getCanvasSize() const;
    void setGridSize(int size);
    int getGridSize() const;
    void setSnapToGrid(bool enabled);
    bool isSnapToGrid() const;

    // 撤销/重做系统
    void executeCommand(QUndoCommand *command);
    QUndoStack *getUndoStack() const { return m_undoStack; }

    // 视图访问
    DesignerGraphicsView *getView() const { return m_view; }
    void moveElements(const QList<GraphicElement *> &elements, const QList<QPointF> &oldPositions, const QList<QPointF> &newPositions);
    void alignElements(const QList<GraphicElement *> &elements, const QList<QPointF> &oldPositions, int alignType);
    void deleteElements(const QList<GraphicElement *> &elements);
    void createElementCommand(GraphicElement::ElementType type, const QPointF &position);
    void dragMoveElements(const QList<GraphicElement *> &elements, const QList<QPointF> &startPositions, const QList<QPointF> &endPositions);
    void distributeElements(const QList<GraphicElement *> &elements, const QList<QPointF> &oldPositions, int distributeType);
    void keyboardMoveElements(const QList<GraphicElement *> &elements, const QPointF &offset);

    // 场景访问
    QGraphicsScene *getScene() const { return m_scene; }

    // 命令执行方法
    void beginMacroCommand(const QString &text);
    void endMacroCommand();

signals:
    void projectChanged();
    void elementSelected(GraphicElement *element);
    void elementAdded(GraphicElement *element);
    void elementRemoved(GraphicElement *element);
    void propertyChanged(const QString &property, const QVariant &value);

private Q_SLOTS:
    void onElementSelectionChanged();
    void onPropertyChanged(const QString &property, const QVariant &value);
    void onSceneChanged();
    void onToolboxItemClicked();
    void onSceneClicked(const QPointF &position); // 处理场景点击事件
    void onElementDropped(int elementType, const QPointF &position);
    void updatePropertyPanel();

    // 项目管理槽函数
    void onNewProject();
    void onOpenProject();
    void onSaveProject();
    void onSaveAsProject();
    void onCloseProject();
    void onExitApplication();

    // 编辑操作槽函数
    void onUndo();
    void onRedo();
    void onCut();
    void onCopy();
    void onPaste();
    void onDelete();
    void onSelectAll();

    // 视图操作槽函数
    void onZoomIn();
    void onZoomOut();
    void onZoomFit();
    void onZoomActual();
    void onToggleGrid();
    void onToggleSnap();
    void onGridSettings(); // 语言切换槽函数
    void onLanguageChanged();
    void onSwitchToEnglish();
    void onSwitchToChinese();

    // 对齐操作槽函数
    void alignLeft();
    void alignRight();
    void alignTop();
    void alignBottom();
    void alignHCenter();
    void alignVCenter();

    // 分布操作槽函数
    void distributeHorizontally();
    void distributeVertically();
    void distributeHSpacing();
    void distributeVSpacing();

    // 层级操作槽函数
    void bringToFront();
    void sendToBack();
    void bringForward();
    void sendBackward();

    // 坐标显示槽函数
    void updateCoordinatesDisplay(const QPointF &position);
    void updateSelectionInfo(); // 拖拽移动槽函数
    void onElementsDragStarted(const QList<quintptr> &itemIds, const QMap<quintptr, QPointF> &startPositions);
    void onElementsDragFinished(const QList<quintptr> &itemIds, const QMap<quintptr, QPointF> &startPositions, const QMap<quintptr, QPointF> &endPositions);

    // 键盘移动槽函数
    void onKeyboardMoveRequested(const QList<quintptr> &itemIds, const QPointF &offset);

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupBottomToolBar(); // 新增底部工具栏
    void setupDockWidgets();
    void setupToolbox();
    void setupPropertyPanel();
    void setupLayerPanel();
    void setupDataPointPanel();
    void setupProjectTreePanel();

    void createActions();
    void connectSignals();
    void initializeDefaultDataSources();
    GraphicElement *createGraphicElement(ElementType type);
    void selectElement(GraphicElement *element);

    // 底部工具栏辅助方法
    void updateSelectedElementPosition(int x, int y);
    void updateSelectedElementSize(int width, int height);

private:
    // 主窗口引用
    QMainWindow *m_mainWindow;
    // UI组件
    QGraphicsScene *m_scene;
    DesignerGraphicsView *m_view;
    // 停靠窗口
    QDockWidget *m_toolboxDock;
    QDockWidget *m_propertyDock;
    QDockWidget *m_layerDock;
    QDockWidget *m_dataPointDock;
    QDockWidget *m_projectTreeDock;
    // 工具面板
    ToolboxWidget *m_toolbox;
    QTableWidget *m_propertyBrowser;
    QTreeWidget *m_layerPanel;
    QTreeWidget *m_dataPointPanel;
    QTreeWidget *m_projectTreePanel;

    // 工具箱管理器
    std::unique_ptr<class ToolboxManager> m_toolboxManager;
    // 当前项目
    QString m_projectFilePath;
    bool m_projectModified;

    // 项目管理
    ProjectManager *m_projectManager;
    Project *m_currentProject; // 当前选择的元素
    QList<GraphicElement *> m_selectedElements;

    // 画布设置
    QSize m_canvasSize;
    int m_gridSize;
    bool m_snapToGrid;
    bool m_showGrid;

    // 坐标显示
    QLabel *m_coordinatesLabel;
    QLabel *m_selectionInfoLabel;

    // 底部工具栏控件
    QSpinBox *m_positionXSpinBox;
    QSpinBox *m_positionYSpinBox;
    QSpinBox *m_widthSpinBox;
    QSpinBox *m_heightSpinBox;
    QComboBox *m_zoomComboBox;

    // 国际化支持
    QTranslator *m_translator;
    QString m_currentLanguage;

    // 撤销/重做
    QUndoStack *m_undoStack;

    // 工具选择状态
    ElementType m_currentToolType;
    bool m_isToolSelected;

    // 元素创建状态标志
    bool m_isCreatingElement;

    // 数据源配置
    QList<DataSourceConfig> m_dataSources;

    // 属性面板
    DevicePropertiesPanel *m_propertiesPanel;
};

#endif // HMI_DESIGNER_H
