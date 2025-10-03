#include "EquipmentManager.h"
#include <QFormLayout>
#include <QDate>
#include <QHeaderView>
#include <QStatusBar>
#include <QToolBar>
#include <QMenuBar>
#include <QInputDialog>
#include <QFileDialog>

EquipmentManager::EquipmentManager(QWidget *parent)
    : QMainWindow(parent), currentRow(-1), darkMode(false)
{
    setupUI();
    createMenuBar();
    createToolBar();
    createStatusBar();
    applyModernStyles();
    setupConnections();
    updateStatistics();

    setWindowTitle("Studio Digital Pro - Gestion d'Équipement");
    setMinimumSize(1200, 800);
    resize(1400, 900);
}

EquipmentManager::~EquipmentManager()
{
}

void EquipmentManager::setupUI()
{
    // Widget empilé pour les différentes pages
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    // ==================== PAGE INVENTAIRE ====================
    inventoryPage = new QWidget();
    QVBoxLayout *inventoryLayout = new QVBoxLayout(inventoryPage);

    // Barre de recherche
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("🔍 Rechercher un équipement...");
    QPushButton *searchButton = new QPushButton("Rechercher");
    searchLayout->addWidget(searchEdit);
    searchLayout->addWidget(searchButton);
    searchLayout->addStretch();

    // Tableau
    equipmentTable = new QTableWidget();
    equipmentTable->setColumnCount(10);
    QStringList headers = {"Nom", "ID", "Catégorie", "État", "Date d'achat", "Prix", "Emprunteur", "Localisation", "N° Série", "Notes"};
    equipmentTable->setHorizontalHeaderLabels(headers);
    equipmentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    equipmentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    equipmentTable->setAlternatingRowColors(true);
    equipmentTable->setSortingEnabled(true);
    equipmentTable->horizontalHeader()->setStretchLastSection(true);

    // Formulaire détaillé
    QGroupBox *formGroup = new QGroupBox("Détails de l'Équipement");
    QFormLayout *formLayout = new QFormLayout(formGroup);

    nameEdit = new QLineEdit();
    idEdit = new QLineEdit();
    categoryCombo = new QComboBox();
    categoryCombo->addItems({"Caméra", "Objectif", "Éclairage", "Audio", "Informatique", "Accessoire", "Studio"});

    stateCombo = new QComboBox();
    stateCombo->addItems({"Disponible", "En location", "En maintenance", "Hors service", "Réservé"});

    purchaseDateEdit = new QDateEdit();
    purchaseDateEdit->setDate(QDate::currentDate());
    purchaseDateEdit->setCalendarPopup(true);

    priceSpin = new QDoubleSpinBox();
    priceSpin->setRange(0, 1000000);
    priceSpin->setPrefix("€ ");
    priceSpin->setDecimals(2);

    borrowerEdit = new QLineEdit();
    locationEdit = new QLineEdit();
    serialNumberEdit = new QLineEdit();
    notesEdit = new QTextEdit();
    notesEdit->setMaximumHeight(100);

    formLayout->addRow("📝 Nom *:", nameEdit);
    formLayout->addRow("🆔 ID *:", idEdit);
    formLayout->addRow("📂 Catégorie:", categoryCombo);
    formLayout->addRow("🔧 État:", stateCombo);
    formLayout->addRow("📅 Date d'achat:", purchaseDateEdit);
    formLayout->addRow("💰 Prix:", priceSpin);
    formLayout->addRow("👤 Emprunteur:", borrowerEdit);
    formLayout->addRow("📍 Localisation:", locationEdit);
    formLayout->addRow("🔢 N° Série:", serialNumberEdit);
    formLayout->addRow("📋 Notes:", notesEdit);

    // Boutons d'action
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    addButton = new QPushButton("➕ Ajouter");
    updateButton = new QPushButton("✏️ Modifier");
    deleteButton = new QPushButton("🗑️ Supprimer");
    clearButton = new QPushButton("🗑️ Vider");

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(updateButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(clearButton);

    formLayout->addRow(buttonLayout);

    inventoryLayout->addLayout(searchLayout);
    inventoryLayout->addWidget(equipmentTable, 2);
    inventoryLayout->addWidget(formGroup, 1);

    // ==================== PAGE TABLEAU DE BORD ====================
    dashboardPage = new QWidget();
    QVBoxLayout *dashboardLayout = new QVBoxLayout(dashboardPage);

    QLabel *dashboardTitle = new QLabel("Tableau de Bord");
    dashboardTitle->setObjectName("dashboardTitle");

    // Widgets de statistiques
    QHBoxLayout *statsLayout = new QHBoxLayout();

    totalEquipmentLabel = createStatCard("Équipements Total", "0", "#3498db");
    availableEquipmentLabel = createStatCard("Disponibles", "0", "#2ecc71");
    inUseEquipmentLabel = createStatCard("En Utilisation", "0", "#e74c3c");
    maintenanceEquipmentLabel = createStatCard("Maintenance", "0", "#f39c12");

    statsLayout->addWidget(totalEquipmentLabel);
    statsLayout->addWidget(availableEquipmentLabel);
    statsLayout->addWidget(inUseEquipmentLabel);
    statsLayout->addWidget(maintenanceEquipmentLabel);

    dashboardLayout->addWidget(dashboardTitle);
    dashboardLayout->addLayout(statsLayout);

    // ==================== PAGE STATISTIQUES ====================
    statsPage = new QWidget();
    QVBoxLayout *statsPageLayout = new QVBoxLayout(statsPage);

    QLabel *statsTitle = new QLabel("📈 Statistiques Avancées");
    statsTitle->setObjectName("statsTitle");
    statsPageLayout->addWidget(statsTitle);

    // Ajouter les pages au stacked widget
    stackedWidget->addWidget(dashboardPage);
    stackedWidget->addWidget(inventoryPage);
    stackedWidget->addWidget(statsPage);

    // Afficher la page d'inventaire par défaut
    showInventory();
}

QLabel* EquipmentManager::createStatCard(const QString &title, const QString &value, const QString &color)
{
    QLabel *card = new QLabel();
    card->setObjectName("statCard");
    card->setStyleSheet(QString(
                            "QLabel#statCard {"
                            "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 %1, stop:1 #2c3e50);"
                            "    border-radius: 15px;"
                            "    padding: 20px;"
                            "    color: white;"
                            "    font-weight: bold;"
                            "    min-width: 200px;"
                            "    min-height: 100px;"
                            "    margin: 5px;"
                            "}"
                            ).arg(color));

    card->setText(QString("<h3 style='margin: 0;'>%1</h3><h1 style='font-size: 32px; margin: 10px 0;'>%2</h1>").arg(title, value));
    card->setAlignment(Qt::AlignCenter);

    return card;
}

void EquipmentManager::createMenuBar()
{
    QMenuBar *menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    // Menu Affichage
    QMenu *viewMenu = menuBar->addMenu("👁️ Affichage");
    dashboardAction = viewMenu->addAction("📊 Tableau de bord");
    inventoryAction = viewMenu->addAction("📦 Inventaire");
    statsAction = viewMenu->addAction("📈 Statistiques");

    connect(dashboardAction, &QAction::triggered, this, &EquipmentManager::showDashboard);
    connect(inventoryAction, &QAction::triggered, this, &EquipmentManager::showInventory);
    connect(statsAction, &QAction::triggered, this, &EquipmentManager::showStatistics);
}

void EquipmentManager::createToolBar()
{
    QToolBar *toolBar = addToolBar("Navigation");
    toolBar->setMovable(false);

    QAction *dashboardToolAction = toolBar->addAction("📊 Dashboard");
    QAction *inventoryToolAction = toolBar->addAction("📦 Inventaire");
    QAction *statsToolAction = toolBar->addAction("📈 Stats");

    connect(dashboardToolAction, &QAction::triggered, this, &EquipmentManager::showDashboard);
    connect(inventoryToolAction, &QAction::triggered, this, &EquipmentManager::showInventory);
    connect(statsToolAction, &QAction::triggered, this, &EquipmentManager::showStatistics);
}

void EquipmentManager::createStatusBar()
{
    statusBar()->showMessage("✅ Prêt - Studio Digital Equipment Manager v2.0");
}

void EquipmentManager::applyModernStyles()
{
    QString styleSheet = R"(
        QMainWindow {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #667eea, stop:1 #764ba2);
            font-family: 'Segoe UI', Arial, sans-serif;
        }

        QLabel#dashboardTitle, QLabel#statsTitle {
            font-size: 28px;
            font-weight: bold;
            color: white;
            padding: 20px;
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #667eea, stop:1 #764ba2);
            border-radius: 10px;
            margin: 10px;
            text-align: center;
        }

        QGroupBox {
            font-weight: bold;
            font-size: 14px;
            border: 2px solid #6c5ce7;
            border-radius: 12px;
            margin-top: 10px;
            padding-top: 15px;
            background-color: rgba(255, 255, 255, 0.95);
        }

        QGroupBox::title {
            subcontrol-origin: margin;
            left: 15px;
            padding: 0 10px 0 10px;
            color: #2d3436;
            font-size: 16px;
        }

        QPushButton {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #6c5ce7, stop:1 #a29bfe);
            border: none;
            border-radius: 8px;
            color: white;
            padding: 12px 20px;
            font-weight: bold;
            font-size: 14px;
            min-width: 100px;
        }

        QPushButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #5b4fcf, stop:1 #9188f0);
        }

        QPushButton:pressed {
            background: #4a3fb8;
        }

        QTableWidget {
            background-color: white;
            alternate-background-color: #f8f9fa;
            selection-background-color: #74b9ff;
            border: 1px solid #ddd;
            gridline-color: #e9ecef;
            border-radius: 8px;
            font-size: 14px;
        }

        QTableWidget::item {
            padding: 12px;
            border-bottom: 1px solid #e9ecef;
        }

        QTableWidget::item:selected {
            background-color: #74b9ff;
            color: white;
        }

        QHeaderView::section {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #6c5ce7, stop:1 #a29bfe);
            color: white;
            padding: 12px;
            border: none;
            font-weight: bold;
            font-size: 13px;
        }

        QLineEdit, QComboBox, QDateEdit, QDoubleSpinBox, QTextEdit {
            padding: 10px;
            border: 2px solid #dfe6e9;
            border-radius: 6px;
            background-color: white;
            font-size: 14px;
        }

        QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QDoubleSpinBox:focus, QTextEdit:focus {
            border-color: #6c5ce7;
            background-color: #f8f9fa;
        }

        QMenuBar {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #6c5ce7, stop:1 #a29bfe);
            color: white;
            font-weight: bold;
        }

        QMenuBar::item {
            background: transparent;
            padding: 8px 15px;
        }

        QMenuBar::item:selected {
            background: rgba(255, 255, 255, 0.2);
            border-radius: 4px;
        }

        QToolBar {
            background: rgba(255, 255, 255, 0.9);
            border: none;
            padding: 5px;
            spacing: 10px;
        }

        QStatusBar {
            background: #2d3436;
            color: white;
            font-weight: bold;
        }
    )";

    this->setStyleSheet(styleSheet);
}

void EquipmentManager::setupConnections()
{
    connect(addButton, &QPushButton::clicked, this, &EquipmentManager::addEquipment);
    connect(deleteButton, &QPushButton::clicked, this, &EquipmentManager::deleteEquipment);
    connect(clearButton, &QPushButton::clicked, this, &EquipmentManager::clearForm);
    connect(updateButton, &QPushButton::clicked, this, &EquipmentManager::updateEquipment);
    connect(searchEdit, &QLineEdit::textChanged, this, &EquipmentManager::searchEquipment);

    connect(equipmentTable, &QTableWidget::itemSelectionChanged, this, &EquipmentManager::onItemSelected);
}

void EquipmentManager::addEquipment()
{
    if (nameEdit->text().isEmpty() || idEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir au moins le nom et l'ID de l'équipement.");
        return;
    }

    int row = equipmentTable->rowCount();
    equipmentTable->insertRow(row);

    equipmentTable->setItem(row, 0, new QTableWidgetItem(nameEdit->text()));
    equipmentTable->setItem(row, 1, new QTableWidgetItem(idEdit->text()));
    equipmentTable->setItem(row, 2, new QTableWidgetItem(categoryCombo->currentText()));
    equipmentTable->setItem(row, 3, new QTableWidgetItem(stateCombo->currentText()));
    equipmentTable->setItem(row, 4, new QTableWidgetItem(purchaseDateEdit->date().toString("dd/MM/yyyy")));
    equipmentTable->setItem(row, 5, new QTableWidgetItem(QString("€ %1").arg(priceSpin->value(), 0, 'f', 2)));
    equipmentTable->setItem(row, 6, new QTableWidgetItem(borrowerEdit->text()));
    equipmentTable->setItem(row, 7, new QTableWidgetItem(locationEdit->text()));
    equipmentTable->setItem(row, 8, new QTableWidgetItem(serialNumberEdit->text()));
    equipmentTable->setItem(row, 9, new QTableWidgetItem(notesEdit->toPlainText()));

    clearForm();
    updateStatistics();
    showNotification("Équipement ajouté avec succès!");
}

void EquipmentManager::deleteEquipment()
{
    if (currentRow == -1) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un équipement à supprimer.");
        return;
    }

    int reply = QMessageBox::question(this, "Confirmation",
                                      "Êtes-vous sûr de vouloir supprimer cet équipement?",
                                      QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        equipmentTable->removeRow(currentRow);
        clearForm();
        currentRow = -1;
        updateStatistics();
        showNotification("Équipement supprimé avec succès!");
    }
}

void EquipmentManager::updateEquipment()
{
    if (currentRow == -1) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un équipement à modifier.");
        return;
    }

    equipmentTable->item(currentRow, 0)->setText(nameEdit->text());
    equipmentTable->item(currentRow, 1)->setText(idEdit->text());
    equipmentTable->item(currentRow, 2)->setText(categoryCombo->currentText());
    equipmentTable->item(currentRow, 3)->setText(stateCombo->currentText());
    equipmentTable->item(currentRow, 4)->setText(purchaseDateEdit->date().toString("dd/MM/yyyy"));
    equipmentTable->item(currentRow, 5)->setText(QString("€ %1").arg(priceSpin->value(), 0, 'f', 2));
    equipmentTable->item(currentRow, 6)->setText(borrowerEdit->text());
    equipmentTable->item(currentRow, 7)->setText(locationEdit->text());
    equipmentTable->item(currentRow, 8)->setText(serialNumberEdit->text());
    equipmentTable->item(currentRow, 9)->setText(notesEdit->toPlainText());

    showNotification("Équipement modifié avec succès!");
}

void EquipmentManager::clearForm()
{
    nameEdit->clear();
    idEdit->clear();
    categoryCombo->setCurrentIndex(0);
    stateCombo->setCurrentIndex(0);
    purchaseDateEdit->setDate(QDate::currentDate());
    priceSpin->setValue(0);
    borrowerEdit->clear();
    locationEdit->clear();
    serialNumberEdit->clear();
    notesEdit->clear();
    currentRow = -1;
}

void EquipmentManager::searchEquipment()
{
    QString searchText = searchEdit->text().toLower();

    for (int i = 0; i < equipmentTable->rowCount(); ++i) {
        bool match = false;
        for (int j = 0; j < equipmentTable->columnCount(); ++j) {
            QTableWidgetItem *item = equipmentTable->item(i, j);
            if (item && item->text().toLower().contains(searchText)) {
                match = true;
                break;
            }
        }
        equipmentTable->setRowHidden(i, !match);
    }
}

void EquipmentManager::showDashboard()
{
    stackedWidget->setCurrentWidget(dashboardPage);
    statusBar()->showMessage("📊 Affichage du tableau de bord");
}

void EquipmentManager::showInventory()
{
    stackedWidget->setCurrentWidget(inventoryPage);
    statusBar()->showMessage("📦 Affichage de l'inventaire");
}

void EquipmentManager::showStatistics()
{
    stackedWidget->setCurrentWidget(statsPage);
    statusBar()->showMessage("📈 Affichage des statistiques");
}

void EquipmentManager::exportToPDF()
{
    showNotification("Fonction PDF à implémenter");
}

void EquipmentManager::importFromCSV()
{
    showNotification("Fonction CSV à implémenter");
}

void EquipmentManager::toggleDarkMode()
{
    showNotification("Mode sombre à implémenter");
}

void EquipmentManager::updateStatistics()
{
    int total = equipmentTable->rowCount();
    int available = 0, inUse = 0, maintenance = 0;

    for (int i = 0; i < total; ++i) {
        QString state = equipmentTable->item(i, 3)->text();
        if (state == "Disponible") available++;
        else if (state == "En location" || state == "Réservé") inUse++;
        else if (state == "En maintenance") maintenance++;
    }

    totalEquipmentLabel->setText(QString("<h3>Équipements Total</h3><h1 style='font-size: 32px; margin: 10px 0;'>%1</h1>").arg(total));
    availableEquipmentLabel->setText(QString("<h3>Disponibles</h3><h1 style='font-size: 32px; margin: 10px 0;'>%1</h1>").arg(available));
    inUseEquipmentLabel->setText(QString("<h3>En Utilisation</h3><h1 style='font-size: 32px; margin: 10px 0;'>%1</h1>").arg(inUse));
    maintenanceEquipmentLabel->setText(QString("<h3>Maintenance</h3><h1 style='font-size: 32px; margin: 10px 0;'>%1</h1>").arg(maintenance));
}

void EquipmentManager::onItemSelected()
{
    QList<QTableWidgetItem*> selected = equipmentTable->selectedItems();
    if (!selected.isEmpty()) {
        currentRow = selected.first()->row();
        nameEdit->setText(equipmentTable->item(currentRow, 0)->text());
        idEdit->setText(equipmentTable->item(currentRow, 1)->text());
        categoryCombo->setCurrentText(equipmentTable->item(currentRow, 2)->text());
        stateCombo->setCurrentText(equipmentTable->item(currentRow, 3)->text());
        purchaseDateEdit->setDate(QDate::fromString(equipmentTable->item(currentRow, 4)->text(), "dd/MM/yyyy"));
        priceSpin->setValue(equipmentTable->item(currentRow, 5)->text().remove("€ ").toDouble());
        borrowerEdit->setText(equipmentTable->item(currentRow, 6)->text());
        locationEdit->setText(equipmentTable->item(currentRow, 7)->text());
        serialNumberEdit->setText(equipmentTable->item(currentRow, 8)->text());
        notesEdit->setText(equipmentTable->item(currentRow, 9)->text());
    }
}

void EquipmentManager::showNotification(const QString &message)
{
    statusBar()->showMessage("✅ " + message, 3000);
}
