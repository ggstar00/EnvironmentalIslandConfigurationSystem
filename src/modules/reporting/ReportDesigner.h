#ifndef REPORT_DESIGNER_H
#define REPORT_DESIGNER_H

#include <QMainWindow>
#include <QMap>
#include <QVariant>
#include <QDateTime>
#include <QTimer>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QJsonObject>
#include <QtCharts>
#include <QtPrintSupport>
#include <memory>

#include "core/CommonTypes.h"

QT_BEGIN_NAMESPACE
QT_USE_NAMESPACE
QT_END_NAMESPACE

// 报表类型
enum class ReportType {
    Tabular,        // 表格报表
    Chart,          // 图表报表
    Trend,          // 趋势图报表
    Summary,        // 汇总报表
    Dashboard,      // 仪表板
    Custom          // 自定义报表
};

// 图表类型
enum class ChartType {
    Line,           // 折线图
    Bar,            // 柱状图
    Pie,            // 饼图
    Area,           // 区域图
    Scatter,        // 散点图
    Gauge,          // 仪表图
    Histogram,      // 直方图
    BoxPlot         // 箱线图
};

// 数据源类型
enum class DataSourceType {
    RealTime,       // 实时数据
    Historical,     // 历史数据
    Database,       // 数据库查询
    Expression,     // 表达式计算
    Script,         // 脚本数据
    External        // 外部数据
};

// 报表元素基类
class ReportElement
{
public:
    enum ElementType {
        Text,
        Image,
        Table,
        Chart,
        Line,
        Rectangle,
        PageBreak,
        Header,
        Footer
    };

    ReportElement(ElementType type) : m_type(type) {}
    virtual ~ReportElement() = default;

    ElementType getType() const { return m_type; }
    
    virtual QJsonObject toJson() const = 0;
    virtual void fromJson(const QJsonObject &json) = 0;
    virtual void render(QPainter *painter, const QRectF &rect) = 0;

protected:
    ElementType m_type;
    QRectF m_geometry;
    QVariantMap m_properties;
};

// 文本元素
class TextElement : public ReportElement
{
public:
    TextElement() : ReportElement(Text) {}
    
    void setText(const QString &text) { m_text = text; }
    QString getText() const { return m_text; }
    
    void setFont(const QFont &font) { m_font = font; }
    QFont getFont() const { return m_font; }
    
    QJsonObject toJson() const override;
    void fromJson(const QJsonObject &json) override;
    void render(QPainter *painter, const QRectF &rect) override;

private:
    QString m_text;
    QFont m_font;
    QColor m_color;
    Qt::Alignment m_alignment;
};

// 表格元素
class TableElement : public ReportElement
{
public:
    TableElement() : ReportElement(Table) {}
    
    void setHeaders(const QStringList &headers) { m_headers = headers; }
    QStringList getHeaders() const { return m_headers; }
    
    void setData(const QList<QStringList> &data) { m_data = data; }
    QList<QStringList> getData() const { return m_data; }
    
    QJsonObject toJson() const override;
    void fromJson(const QJsonObject &json) override;
    void render(QPainter *painter, const QRectF &rect) override;

private:
    QStringList m_headers;
    QList<QStringList> m_data;
    QList<int> m_columnWidths;
};

// 图表元素
class ChartElement : public ReportElement
{
public:
    ChartElement() : ReportElement(Chart), m_chart(nullptr) {}
    ~ChartElement();
    
    void setChartType(ChartType type) { m_chartType = type; }
    ChartType getChartType() const { return m_chartType; }
    
    void setTitle(const QString &title) { m_title = title; }
    QString getTitle() const { return m_title; }
    
    void setData(const QMap<QString, QVariantList> &data) { m_data = data; }
    QMap<QString, QVariantList> getData() const { return m_data; }
    
    QJsonObject toJson() const override;
    void fromJson(const QJsonObject &json) override;
    void render(QPainter *painter, const QRectF &rect) override;

private:
    void createChart();
    void updateChart();
    
    ChartType m_chartType;
    QString m_title;
    QMap<QString, QVariantList> m_data;    QChart* m_chart;
};

// 报表配置
struct ReportConfig {
    QString reportId;
    QString name;
    QString description;
    ReportType type;
    
    // 页面设置
    QPageSize pageSize;
    QMarginsF margins;
    QPageLayout::Orientation orientation;
    
    // 数据源
    QList<DataSourceConfig> dataSources;
    
    // 调度设置
    bool schedulingEnabled;
    QString cronExpression;
    QStringList recipients;
    QString outputFormat;   // PDF, Excel, CSV
    QString outputPath;
    
    // 模板设置
    bool isTemplate;
    QString templateCategory;
    QVariantMap templateParams;
};

class ReportDesigner : public QMainWindow
{
    Q_OBJECT

public:
    explicit ReportDesigner(QWidget *parent = nullptr);
    ~ReportDesigner();

    // 基础方法
    bool initialize();
    void shutdown();
    bool isHealthy() const;
    bool createReport(const QString &templateName, const QVariantMap &data);
    bool exportReport(const QString &reportId, const QString &format, const QString &filePath);

    // 报表管理
    bool newReport();
    bool openReport(const QString &filePath);
    bool saveReport();
    bool saveReportAs(const QString &filePath);
    void closeReport();

    // 元素操作
    void addElement(ReportElement::ElementType type, const QPointF &position = QPointF());
    void deleteSelectedElements();
    void copySelectedElements();
    void pasteElements();

    // 数据源管理
    bool addDataSource(const DataSourceConfig &config);
    bool removeDataSource(const QString &sourceId);
    bool updateDataSource(const DataSourceConfig &config);
    QList<DataSourceConfig> getDataSources() const;

    // 报表生成
    bool generateReport();
    bool generateReportToPDF(const QString &filePath);
    bool generateReportToExcel(const QString &filePath);
    bool previewReport();

    // 模板管理
    bool saveAsTemplate(const QString &templateName, const QString &category);
    bool loadTemplate(const QString &templateId);
    QStringList getTemplateList() const;

    // 调度管理
    bool scheduleReport(const ReportConfig &config);
    bool unscheduleReport(const QString &reportId);
    QList<ReportConfig> getScheduledReports() const;

signals:
    void reportGenerated(const QString &reportId);
    void reportFailed(const QString &reportId, const QString &error);
    void elementSelected(ReportElement *element);    void dataSourceChanged();

private Q_SLOTS:
    void onElementSelectionChanged();
    void onPropertyChanged();
    void onDataSourceRefresh();
    void onScheduleTimerTimeout();
    void updatePreview();

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupDockWidgets();
    void setupPropertyPanel();
    void setupDataSourcePanel();
    void setupPreviewPanel();
    
    void createActions();
    void connectSignals();
    
    ReportElement* createElement(ReportElement::ElementType type);
    void selectElement(ReportElement *element);
    
    // 数据处理
    QVariantList fetchDataFromSource(const DataSourceConfig &config);
    void refreshDataSources();
    
    // 报表渲染
    void renderReport(QPainter *painter, const QRectF &pageRect);
    void renderElement(ReportElement *element, QPainter *painter, const QRectF &rect);
    
    // UI组件
    QGraphicsScene* m_scene;
    QGraphicsView* m_view;
    
    // 停靠窗口
    QDockWidget* m_toolboxDock;
    QDockWidget* m_propertyDock;
    QDockWidget* m_dataSourceDock;
    QDockWidget* m_previewDock;
    
    // 当前报表
    QString m_reportFilePath;
    ReportConfig m_reportConfig;
    QList<std::unique_ptr<ReportElement>> m_elements;
    bool m_reportModified;
    
    // 数据源
    QMap<QString, DataSourceConfig> m_dataSources;
    QMap<QString, QVariantList> m_dataCache;
    QTimer* m_dataRefreshTimer;
    
    // 选择的元素
    QList<ReportElement*> m_selectedElements;
    
    // 调度器
    QMap<QString, QTimer*> m_scheduleTimers;
    
    // 预览
    QPrinter* m_printer;
    QPrintPreviewWidget* m_previewWidget;
};

// 报表调度器
class ReportScheduler : public QObject
{
    Q_OBJECT

public:
    explicit ReportScheduler(QObject *parent = nullptr);
    ~ReportScheduler();

    bool addScheduledReport(const ReportConfig &config);
    bool removeScheduledReport(const QString &reportId);
    bool updateScheduledReport(const ReportConfig &config);
    QList<ReportConfig> getScheduledReports() const;

    void startScheduler();
    void stopScheduler();

signals:
    void reportGenerated(const QString &reportId, const QString &filePath);
    void reportFailed(const QString &reportId, const QString &error);
    void error(const QString &message);

private Q_SLOTS:
    void onScheduleTimeout();

private:
    void parseSchedule(const QString &reportId);
    bool generateScheduledReport(const ReportConfig &config);
    bool sendReport(const ReportConfig &config, const QString &filePath);    QMap<QString, ReportConfig> m_scheduledReports;
    QMap<QString, QTimer*> m_timers;
    bool m_running;
    bool m_initialized;
};

#endif // REPORT_DESIGNER_H
