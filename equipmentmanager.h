#ifndef EQUIPMENTMANAGER_H
#define EQUIPMENTMANAGER_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QStackedWidget>
#include <QStatusBar>
#include <QToolBar>
#include <QAction>
#include <QTextEdit>

class EquipmentManager : public QMainWindow
{
    Q_OBJECT

public:
    EquipmentManager(QWidget *parent = nullptr);
    ~EquipmentManager();

private slots:
    void addEquipment();
    void deleteEquipment();
    void clearForm();
    void updateEquipment();
    void searchEquipment();
    void showDashboard();
    void showInventory();
    void showStatistics();
    void exportToPDF();
    void importFromCSV();
    void toggleDarkMode();
    void updateStatistics();
    void onItemSelected();
    void showNotification(const QString &message);

private:
    void setupUI();
    void createMenuBar();
    void createToolBar();
    void createStatusBar();
    void applyModernStyles();
    void setupConnections();
    QLabel* createStatCard(const QString &title, const QString &value, const QString &color);

    // Widgets principaux
    QStackedWidget *stackedWidget;
    QWidget *dashboardPage;
    QWidget *inventoryPage;
    QWidget *statsPage;

    // Dashboard widgets
    QLabel *totalEquipmentLabel;
    QLabel *availableEquipmentLabel;
    QLabel *inUseEquipmentLabel;
    QLabel *maintenanceEquipmentLabel;
    QWidget *categoryChartPlaceholder;
    QWidget *statusChartPlaceholder;

    // Inventory widgets
    QTableWidget *equipmentTable;
    QLineEdit *searchEdit;

    // Formulaire
    QLineEdit *nameEdit;
    QLineEdit *idEdit;
    QComboBox *categoryCombo;
    QComboBox *stateCombo;
    QDateEdit *purchaseDateEdit;
    QDoubleSpinBox *priceSpin;
    QLineEdit *borrowerEdit;
    QLineEdit *locationEdit;
    QLineEdit *serialNumberEdit;
    QTextEdit *notesEdit;

    // Boutons
    QPushButton *addButton;
    QPushButton *deleteButton;
    QPushButton *updateButton;
    QPushButton *clearButton;
    QPushButton *exportButton;
    QPushButton *importButton;

    // Actions
    QAction *dashboardAction;
    QAction *inventoryAction;
    QAction *statsAction;
    QAction *darkModeAction;

    // Données
    int currentRow;
    bool darkMode;
};

#endif // EQUIPMENTMANAGER_H
