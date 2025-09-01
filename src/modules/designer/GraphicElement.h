#ifndef GRAPHICELEMENT_H
#define GRAPHICELEMENT_H

#include <QObject>
#include <QGraphicsItem>
#include <QPointF>
#include <QSizeF>
#include <QVariant>
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QGraphicsSceneContextMenuEvent> // 新增：右键菜单事件支持
#include <QSvgRenderer>                   // 新增：SVG渲染支持
#include <QIcon>                          // 新增：图标支持

class GraphicElement : public QObject, public QGraphicsItem
{
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)

public:
    enum ElementType
    {
        Button = 0,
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
        Custom,

        // 脱硫设备
        FGDTower = 100,
        CirculationPump,
        StorageTank,
        DewateringSystem,
        BoosterFan,
        OxidationTank,
        RecirculationPump,
        MistEliminator,
        Agitator,

        // 脱硝设备
        SCRReactor = 200,
        AmmoniaTank,
        CatalystModule,
        InjectionGrid,
        SootBlower,
        UreaTank,
        SCRHeater,
        DosingPump,
        SCRDosingPump, // 脱硝专用加药泵
        MixingTank,

        // 除尘设备
        ESPField = 300,
        BagFilter,
        AshHopper,
        AshConveyor,
        DustCollector,
        CycloneSeparator,
        WetScrubber,
        FilterBag,
        PulseValve,
        ScrewConveyor,
        SprayGrid,
        Conveyor,

        // 监测仪表
        Flowmeter = 400,
        PressureGauge,
        Thermometer,
        LevelGauge,
        SO2Analyzer,
        NOxAnalyzer,
        DustMeter,
        TemperatureSensor,
        PHMeter,
        COAnalyzer,
        O2Analyzer,
        OpacityMeter,
        LevelTransmitter,
        DPTransmitter,

        // 工艺设备
        ChemicalReactor = 500,
        GasLiquidSeparator,
        ProcessFilter,
        Crystallizer,
        Centrifuge,
        RotaryDryer,

        // 电气设备
        Transformer = 600,
        MotorControlCenter,
        Switchgear,
        UPSSystem,
        EmergencyGenerator,

        // 公用系统
        AirCompressor = 700,
        CoolingTower,
        HeatExchanger,
        WaterTank,
        ChemicalDosingPump,
        SteamGenerator,
        WasteWaterTank,
        Clarifier,
        NeutralizationTank,
        SludgePump,

        // 控制元件
        ControlValve = 800,
        CheckValve,
        SafetyValve,
        GateValve,
        BallValve,
        ButterflyValve,
        ReliefValve,
        Damper,
        VariableFrequencyDrive,
        SoftStarter,
        ContactorRelay,
        MotorStarter,
        CircuitBreaker,
        DisconnectSwitch,
        FuseBox,

        // 数据显示元件
        TrendChart = 900,
        BarChart,
        AlarmList,
        StatusIndicator,

        // 连接元件
        PipeConnection = 1000,
        ValveConnection,
        DamperConnection,
        Ductwork
    };

    explicit GraphicElement(ElementType type = Rectangle, QGraphicsItem *parent = nullptr);
    virtual ~GraphicElement();

    // Basic properties
    ElementType elementType() const { return m_type; }
    void setElementType(ElementType type) { m_type = type; }

    QString name() const { return m_name; }
    void setName(const QString &name) { m_name = name; }

    // Size management
    QSizeF getSize() const { return m_size; }
    void setSize(const QSizeF &size)
    {
        m_size = size;
        update();
    }

    // Data binding
    QString dataSource() const { return m_dataSource; }
    void setDataSource(const QString &source) { m_dataSource = source; }

    QVariant value() const { return m_value; }
    void setValue(const QVariant &value);

    // Animation and effects
    bool isAnimated() const { return m_animated; }
    void setAnimated(bool animated) { m_animated = animated; }

    // QGraphicsItem interface
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

    // Configuration
    QVariantMap properties() const { return m_properties; }
    void setProperties(const QVariantMap &props) { m_properties = props; }

    QVariant property(const QString &key) const { return m_properties.value(key); }
    void setProperty(const QString &key, const QVariant &value) { m_properties[key] = value; }

signals:
    void valueChanged(const QVariant &value);
    void clicked();
    void doubleClicked();
    void deleteRequested(); // 新增：请求删除信号

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override;
    void contextMenuEvent(QGraphicsSceneContextMenuEvent *event) override; // 新增：右键菜单事件

private:
    ElementType m_type;
    QString m_name;
    QString m_dataSource;
    QVariant m_value;
    bool m_animated;
    QVariantMap m_properties;
    QSizeF m_size;
    QString m_iconPath;          // 新增：SVG图标路径
    QSvgRenderer *m_svgRenderer; // 新增：SVG渲染器

    void updateAppearance();
    QString getDefaultIconPath(ElementType type) const;               // 新增：获取默认图标路径
    void paintSVGIcon(QPainter *painter, const QRectF &rect);         // 新增：绘制SVG图标
    void paintWithSVGFallback(QPainter *painter, const QRectF &rect); // 新增：SVG优先绘制方法
    void paintRectangle(QPainter *painter, const QRectF &rect);
    void paintCircle(QPainter *painter, const QRectF &rect);
    void paintLine(QPainter *painter, const QRectF &rect);
    void paintText(QPainter *painter, const QRectF &rect);
    void paintImage(QPainter *painter, const QRectF &rect);
    void paintButton(QPainter *painter, const QRectF &rect);
    void paintGauge(QPainter *painter, const QRectF &rect);
    void paintChart(QPainter *painter, const QRectF &rect);
    void paintValve(QPainter *painter, const QRectF &rect);
    void paintPump(QPainter *painter, const QRectF &rect);
    void paintTank(QPainter *painter, const QRectF &rect);
    void paintPipe(QPainter *painter, const QRectF &rect);

    // 工业设备专用绘制方法
    // 脱硫设备
    void paintFGDTower(QPainter *painter, const QRectF &rect);
    void paintCirculationPump(QPainter *painter, const QRectF &rect);
    void paintStorageTank(QPainter *painter, const QRectF &rect);
    void paintDewateringSystem(QPainter *painter, const QRectF &rect);
    void paintBoosterFan(QPainter *painter, const QRectF &rect);
    void paintOxidationTank(QPainter *painter, const QRectF &rect);
    void paintRecirculationPump(QPainter *painter, const QRectF &rect);
    void paintMistEliminator(QPainter *painter, const QRectF &rect);
    void paintAgitator(QPainter *painter, const QRectF &rect);

    // 脱硝设备
    void paintSCRReactor(QPainter *painter, const QRectF &rect);
    void paintAmmoniaTank(QPainter *painter, const QRectF &rect);
    void paintCatalystModule(QPainter *painter, const QRectF &rect);
    void paintInjectionGrid(QPainter *painter, const QRectF &rect);
    void paintSootBlower(QPainter *painter, const QRectF &rect);
    void paintUreaTank(QPainter *painter, const QRectF &rect);
    void paintSCRHeater(QPainter *painter, const QRectF &rect);
    void paintDosingPump(QPainter *painter, const QRectF &rect);
    void paintMixingTank(QPainter *painter, const QRectF &rect);

    // 除尘设备
    void paintESPField(QPainter *painter, const QRectF &rect);
    void paintBagFilter(QPainter *painter, const QRectF &rect);
    void paintAshHopper(QPainter *painter, const QRectF &rect);
    void paintAshConveyor(QPainter *painter, const QRectF &rect);
    void paintDustCollector(QPainter *painter, const QRectF &rect);
    void paintCycloneSeparator(QPainter *painter, const QRectF &rect);
    void paintWetScrubber(QPainter *painter, const QRectF &rect);
    void paintFilterBag(QPainter *painter, const QRectF &rect);
    void paintPulseValve(QPainter *painter, const QRectF &rect);
    void paintScrewConveyor(QPainter *painter, const QRectF &rect);
    void paintSprayGrid(QPainter *painter, const QRectF &rect);
    void paintConveyor(QPainter *painter, const QRectF &rect);

    // 监测仪表设备
    void paintFlowmeter(QPainter *painter, const QRectF &rect);
    void paintPressureGauge(QPainter *painter, const QRectF &rect);
    void paintThermometer(QPainter *painter, const QRectF &rect);
    void paintLevelGauge(QPainter *painter, const QRectF &rect);
    void paintSO2Analyzer(QPainter *painter, const QRectF &rect);
    void paintNOxAnalyzer(QPainter *painter, const QRectF &rect);
    void paintDustMeter(QPainter *painter, const QRectF &rect);
    void paintTemperatureSensor(QPainter *painter, const QRectF &rect);
    void paintPHMeter(QPainter *painter, const QRectF &rect);
    void paintCOAnalyzer(QPainter *painter, const QRectF &rect);
    void paintO2Analyzer(QPainter *painter, const QRectF &rect);
    void paintOpacityMeter(QPainter *painter, const QRectF &rect);
    void paintLevelTransmitter(QPainter *painter, const QRectF &rect);
    void paintDPTransmitter(QPainter *painter, const QRectF &rect);

    void paintControlPoints(QPainter *painter, const QRectF &rect); // 绘制选择控制点
};

#endif // GRAPHICELEMENT_H
