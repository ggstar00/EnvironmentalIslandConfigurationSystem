#ifndef RUNTIMEWINDOW_H
#define RUNTIMEWINDOW_H

#include <QMainWindow>
#include <QToolBar>
#include <QMenuBar>
#include <QStatusBar>
#include <QDockWidget>
#include <QTreeWidget>
#include <QTableWidget>
#include <QTabWidget>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QTimer>
#include <QLabel>
#include <QProgressBar>
#include <QSplitter>
#include <QTextEdit>
#include <QHeaderView>

class HMIDesigner;
class AlarmManager;
class HistorianManager;
class ProjectManager;
class Project;
class CommunicationManager;

class RuntimeWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit RuntimeWindow(QWidget *parent = nullptr);
    virtual ~RuntimeWindow();    // Runtime control
    void startRuntime();
    void stopRuntime();
    bool isRunning() const { return m_running; }// Project loading
    void loadProject(const QString &projectPath);
    void closeProject();

    // Display management
    void showDisplay(const QString &displayName);
    QStringList availableDisplays() const;
    QString currentDisplay() const;
    
    // Runtime specific methods
    void showProjectSelector();
    void enterFullscreenMode();
    void exitFullscreenMode();
    void showAlarmSummary();
    void showTrendViewer();
    void showSystemStatus();
    
    // Data management
    void refreshData();
    void acknowledgeAlarms();
    void setTagValue(const QString &tagName, const QVariant &value);
    QVariant getTagValue(const QString &tagName) const;

signals:
    void runtimeStarted();
    void runtimeStopped();
    void displayChanged(const QString &displayName);
    void alarmOccurred(const QString &message);
    void dataRefreshed();
    void tagValueChanged(const QString &tagName, const QVariant &value);

public Q_SLOTS:
    void onStartRuntime();
    void onStopRuntime();
    void onLoadProject();
    void onCloseProject();
    void onShowDisplay();
    void onPreviousDisplay();
    void onNextDisplay();
    
    // Alarm operations
    void onShowAlarms();
    void onAcknowledgeAlarm();
    void onAcknowledgeAllAlarms();
    
    // Trending and history
    void onShowTrends();
    void onShowHistory();
    void onExportData();

protected:
    void closeEvent(QCloseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private Q_SLOTS:
    void onUpdateDisplay();
    void onAlarmStateChanged();
    void onCommunicationError();
    void onSystemStatusUpdate();
    void updateStatusBar();
    void updateRuntimeData();
    void onProjectLoaded(Project *project);
    void onError(const QString &message);

private:
    // Private helper methods
    void setupConnections();
    void setupRuntimeArea(QSplitter *parent);
    void setupMonitorPanel(QSplitter *parent);
    void updateRuntimeInterface();
    void setCurrentProject(Project *project);
    
    // UI Components
    QMenuBar *m_menuBar;
    QToolBar *m_mainToolBar;
    QStatusBar *m_statusBar;
    
    // Status indicators
    QLabel *m_runtimeStatusLabel;
    QLabel *m_communicationStatusLabel;
    QLabel *m_alarmCountLabel;
    QLabel *m_statusLabel;
    QLabel *m_connectionLabel;
    QProgressBar *m_cpuUsageBar;
    QProgressBar *m_memoryUsageBar;
    
    // Project management
    ProjectManager *m_projectManager;
    Project *m_currentProject;
    
    // Dock widgets
    QDockWidget *m_alarmDock;
    QDockWidget *m_trendDock;
    QDockWidget *m_diagnosticDock;
    
    // Central widget
    QTabWidget *m_displayTabs;
    QGraphicsView *m_runtimeView;
    QGraphicsScene *m_runtimeScene;
    
    // Alarm panel
    QTableWidget *m_alarmTable;
    QTreeWidget *m_diagnosticTree;
    
    // System components
    HMIDesigner *m_designer;
    AlarmManager *m_alarmManager;
    HistorianManager *m_historian;
    CommunicationManager *m_communication;
    
    // Runtime state
    QString m_projectPath;
    QString m_currentDisplay;
    QStringList m_availableDisplays;
    bool m_running;
    QTimer *m_updateTimer;
    QTimer *m_statusTimer;
    
    void setupUI();
    void setupMenus();    // Additional runtime UI components
    QWidget *m_runtimeArea;
    QTableWidget *m_dataTable;
    QTextEdit *m_systemStatus;
    
    void setupToolbars();
    void setupDockWidgets();
    void setupStatusBar();
    void connectSignals();
    
    void loadDisplays();
    void updateAlarmTable();
    void updateDiagnostics();
    void updateSystemStatus();
    
    bool confirmStopRuntime();
    void saveRuntimeSettings();
    void loadRuntimeSettings();
};

#endif // RUNTIMEWINDOW_H
