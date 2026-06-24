#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QInputDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QLineEdit>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QTextBrowser>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QPieSeries>
#include <QtCharts/QLineSeries>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <sstream>

static bool containsIgnoreCase(const QString& text, const QString& pattern) {
    return text.toLower().contains(pattern.toLower());
}

MainWindow::MainWindow(const QString& role, QWidget* parent) : QMainWindow(parent), userRole(role) {
    this->setWindowTitle("Smart Hospital Patient Management System");
    resize(1100, 700);

    QWidget* central = new QWidget(this);
    QVBoxLayout* rootLayout = new QVBoxLayout(central);
    QHBoxLayout* mainLayout = new QHBoxLayout();

    // Sidebar
    QVBoxLayout* sidebar = new QVBoxLayout();
    QPushButton* dashboardBtn = new QPushButton("🏥 Dashboard");
    QPushButton* patientsBtn = new QPushButton("👤 Patients");
    QPushButton* doctorsBtn = new QPushButton("👨‍⚕ Doctors");
    QPushButton* appointBtn = new QPushButton("📅 Appointments");
    QPushButton* billingBtn = new QPushButton("💳 Billing");
    QPushButton* reportsBtn = new QPushButton("📊 Reports");
    QPushButton* oopBtn = new QPushButton("🧠 OOP Concepts");
    sidebar->addWidget(dashboardBtn);
    sidebar->addWidget(patientsBtn);
    sidebar->addWidget(doctorsBtn);
    sidebar->addWidget(appointBtn);
    sidebar->addWidget(billingBtn);
    sidebar->addWidget(reportsBtn);
    sidebar->addWidget(oopBtn);
    sidebar->addStretch();

    // Stack
    stack = new QStackedWidget();
    stack->addWidget(createDashboard());
    stack->addWidget(createPatientsPage());
    stack->addWidget(createDoctorsPage());
    stack->addWidget(createAppointmentsPage());
    stack->addWidget(createBillingPage());
    stack->addWidget(createReportsPage());
    stack->addWidget(createOOPPage());

    mainLayout->addLayout(sidebar, 1);
    mainLayout->addWidget(stack, 5);

    statusLabel = new QLabel(QString("Role: %1 | Ready").arg(userRole));
    statusLabel->setStyleSheet("color:#888; padding:6px;");

    rootLayout->addLayout(mainLayout);
    rootLayout->addWidget(statusLabel);
    setCentralWidget(central);

    connect(dashboardBtn, &QPushButton::clicked, [this](){ stack->setCurrentIndex(0); refreshDashboard(); });
    connect(patientsBtn, &QPushButton::clicked, [this](){ stack->setCurrentIndex(1); refreshPatientsTable(); });
    connect(doctorsBtn, &QPushButton::clicked, [this](){ stack->setCurrentIndex(2); refreshDoctorsTable(); });
    connect(appointBtn, &QPushButton::clicked, [this](){ stack->setCurrentIndex(3); refreshAppointmentsTable(); });
    connect(billingBtn, &QPushButton::clicked, [this](){ stack->setCurrentIndex(4); refreshBillsTable(); });
    connect(reportsBtn, &QPushButton::clicked, [this](){ stack->setCurrentIndex(5); refreshReports(); });
    connect(oopBtn, &QPushButton::clicked, [this](){ stack->setCurrentIndex(6); });

    // load data first
    system.loadAll("data/");
    refreshDashboard();
}

MainWindow::~MainWindow(){}

QWidget* MainWindow::createDashboard(){
    QWidget* w = new QWidget();
    QVBoxLayout* l = new QVBoxLayout(w);
    QLabel* title = new QLabel("Dashboard");
    title->setStyleSheet("font-size:24px;font-weight:bold;");
    l->addWidget(title);

    QLabel* summaryLabel = new QLabel();
    summaryLabel->setObjectName("dashboardSummary");
    summaryLabel->setWordWrap(true);
    summaryLabel->setStyleSheet("font-size:14px; color:#DDD; padding:12px; background:rgba(255,255,255,0.04); border-radius:12px;");
    l->addWidget(summaryLabel);

    QHBoxLayout* chartRow = new QHBoxLayout();
    patientChartView = new QtCharts::QChartView();
    revenueChartView = new QtCharts::QChartView();
    appointmentChartView = new QtCharts::QChartView();
    chartRow->addWidget(patientChartView);
    chartRow->addWidget(revenueChartView);
    chartRow->addWidget(appointmentChartView);
    l->addLayout(chartRow);
    l->addStretch();
    return w;
}

QWidget* MainWindow::createPatientsPage(){
    QWidget* w = new QWidget();
    QVBoxLayout* l = new QVBoxLayout(w);

    QHBoxLayout* topRow = new QHBoxLayout();
    patientSearchEdit = new QLineEdit();
    patientSearchEdit->setPlaceholderText("Search by ID, name or disease...");
    QPushButton* addBtn = new QPushButton("Add Patient");
    QPushButton* editBtn = new QPushButton("Edit Selected");
    QPushButton* delBtn = new QPushButton("Delete Selected");
    topRow->addWidget(patientSearchEdit);
    topRow->addWidget(addBtn);
    topRow->addWidget(editBtn);
    topRow->addWidget(delBtn);
    l->addLayout(topRow);

    patientsTable = new QTableWidget();
    patientsTable->setColumnCount(7);
    QStringList headers{"ID","Name","Age","Gender","Contact","Disease","DoctorID"};
    patientsTable->setHorizontalHeaderLabels(headers);
    patientsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    l->addWidget(patientsTable);

    connect(patientSearchEdit, &QLineEdit::textChanged, this, [this](const QString& text){ refreshPatientsTable(text); });
    connect(addBtn, &QPushButton::clicked, this, [this](){ showPatientForm(); });
    connect(editBtn, &QPushButton::clicked, this, [this](){
        auto items = patientsTable->selectedItems();
        if(items.isEmpty()){ showNotification("Select a patient to edit.", "Please choose a row first."); return; }
        int id = patientsTable->item(items.first()->row(), 0)->text().toInt();
        Patient* p = system.searchPatient(id);
        if(p) showPatientForm(p);
    });
    connect(delBtn, &QPushButton::clicked, this, [this](){
        auto items = patientsTable->selectedItems();
        if(items.isEmpty()){ showNotification("Select patient", "Please choose a row first."); return; }
        int id = patientsTable->item(items.first()->row(), 0)->text().toInt();
        if(!confirmAction("Delete Patient", "Delete selected patient permanently?")) return;
        if(system.deletePatient(id)){
            system.saveAll("data/");
            refreshPatientsTable();
            refreshDashboard();
            showNotification("Patient Deleted", "Patient deleted successfully.");
        }
    });

    return w;
}

QWidget* MainWindow::createDoctorsPage(){
    QWidget* w = new QWidget();
    QVBoxLayout* l = new QVBoxLayout(w);

    QHBoxLayout* topRow = new QHBoxLayout();
    doctorSearchEdit = new QLineEdit();
    doctorSearchEdit->setPlaceholderText("Search by ID, name or specialization...");
    QPushButton* addBtn = new QPushButton("Add Doctor");
    QPushButton* editBtn = new QPushButton("Edit Selected");
    QPushButton* delBtn = new QPushButton("Delete Selected");
    topRow->addWidget(doctorSearchEdit);
    topRow->addWidget(addBtn);
    topRow->addWidget(editBtn);
    topRow->addWidget(delBtn);
    l->addLayout(topRow);

    doctorsTable = new QTableWidget();
    doctorsTable->setColumnCount(7);
    QStringList headers{"ID","Name","Spec","Experience","Availability","Age","Gender/Contact"};
    doctorsTable->setHorizontalHeaderLabels(headers);
    doctorsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    l->addWidget(doctorsTable);

    connect(doctorSearchEdit, &QLineEdit::textChanged, this, [this](const QString& text){ refreshDoctorsTable(text); });
    connect(addBtn, &QPushButton::clicked, this, [this](){ showDoctorForm(); });
    connect(editBtn, &QPushButton::clicked, this, [this](){
        auto items = doctorsTable->selectedItems();
        if(items.isEmpty()){ showNotification("Select a doctor to edit.", "Please choose a row first."); return; }
        int id = doctorsTable->item(items.first()->row(), 0)->text().toInt();
        Doctor* d = system.searchDoctor(id);
        if(d) showDoctorForm(d);
    });
    connect(delBtn, &QPushButton::clicked, this, [this](){
        auto items = doctorsTable->selectedItems();
        if(items.isEmpty()){ showNotification("Select doctor", "Please choose a row first."); return; }
        int id = doctorsTable->item(items.first()->row(), 0)->text().toInt();
        if(!confirmAction("Delete Doctor", "Delete selected doctor permanently?")) return;
        if(system.deleteDoctor(id)){
            system.saveAll("data/");
            refreshDoctorsTable();
            refreshDashboard();
            showNotification("Doctor Deleted", "Doctor deleted successfully.");
        }
    });

    return w;
}

QWidget* MainWindow::createAppointmentsPage(){
    QWidget* w = new QWidget();
    QVBoxLayout* l = new QVBoxLayout(w);

    QHBoxLayout* topRow = new QHBoxLayout();
    QLineEdit* appointmentSearch = new QLineEdit();
    appointmentSearch->setPlaceholderText("Search by patient ID, doctor ID or status...");
    QPushButton* addBtn = new QPushButton("Book Appointment");
    QPushButton* editBtn = new QPushButton("Update Selected");
    QPushButton* cancelBtn = new QPushButton("Cancel Selected");
    topRow->addWidget(appointmentSearch);
    topRow->addWidget(addBtn);
    topRow->addWidget(editBtn);
    topRow->addWidget(cancelBtn);
    l->addLayout(topRow);

    appointmentsTable = new QTableWidget();
    appointmentsTable->setColumnCount(5);
    QStringList headers{"ID","PatientID","DoctorID","DateTime","Status"};
    appointmentsTable->setHorizontalHeaderLabels(headers);
    appointmentsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    l->addWidget(appointmentsTable);

    connect(appointmentSearch, &QLineEdit::textChanged, this, [this, appointmentSearch](){
        QString filter = appointmentSearch->text().trimmed();
        appointmentsTable->setRowCount(0);
        int row = 0;
        for(auto &a : system.appointments){
            if(!filter.isEmpty()){
                QString status = QString::fromStdString(a.status);
                if(!QString::number(a.patientId).contains(filter) && !QString::number(a.doctorId).contains(filter) && !status.contains(filter, Qt::CaseInsensitive)) continue;
            }
            appointmentsTable->insertRow(row);
            appointmentsTable->setItem(row,0,new QTableWidgetItem(QString::number(a.id)));
            appointmentsTable->setItem(row,1,new QTableWidgetItem(QString::number(a.patientId)));
            appointmentsTable->setItem(row,2,new QTableWidgetItem(QString::number(a.doctorId)));
            appointmentsTable->setItem(row,3,new QTableWidgetItem(QString::fromStdString(a.dateTime)));
            appointmentsTable->setItem(row,4,new QTableWidgetItem(QString::fromStdString(a.status)));
            row++;
        }
    });

    connect(addBtn, &QPushButton::clicked, this, [this](){ showAppointmentForm(); });
    connect(editBtn, &QPushButton::clicked, this, [this](){
        auto items = appointmentsTable->selectedItems();
        if(items.isEmpty()){ showNotification("Select an appointment to update.", "Please choose a row first."); return; }
        int id = appointmentsTable->item(items.first()->row(), 0)->text().toInt();
        for(auto &a : system.appointments){ if(a.id == id){ showAppointmentForm(&a); break; }}
    });
    connect(cancelBtn, &QPushButton::clicked, this, [this](){
        auto items = appointmentsTable->selectedItems();
        if(items.isEmpty()){ showNotification("Select appointment", "Please choose a row first."); return; }
        int id = appointmentsTable->item(items.first()->row(), 0)->text().toInt();
        if(!confirmAction("Cancel Appointment", "Cancel selected appointment?")) return;
        if(system.cancelAppointment(id)){
            system.saveAll("data/");
            refreshAppointmentsTable();
            refreshDashboard();
            showNotification("Appointment Cancelled", "Appointment cancelled successfully.");
        }
    });

    return w;
}

QWidget* MainWindow::createBillingPage(){
    QWidget* w = new QWidget();
    QVBoxLayout* l = new QVBoxLayout(w);

    QHBoxLayout* topRow = new QHBoxLayout();
    QLineEdit* billSearch = new QLineEdit();
    billSearch->setPlaceholderText("Search bills by ID or patient ID...");
    QPushButton* genBtn = new QPushButton("Generate Bill");
    QPushButton* editBtn = new QPushButton("Update Selected");
    QPushButton* delBtn = new QPushButton("Delete Selected");
    topRow->addWidget(billSearch);
    topRow->addWidget(genBtn);
    topRow->addWidget(editBtn);
    topRow->addWidget(delBtn);
    l->addLayout(topRow);

    billsTable = new QTableWidget();
    billsTable->setColumnCount(5);
    QStringList headers{"ID","PatientID","Consultation","Medicine","Lab"};
    billsTable->setHorizontalHeaderLabels(headers);
    billsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    l->addWidget(billsTable);

    connect(billSearch, &QLineEdit::textChanged, this, [this, billSearch](){
        QString filter = billSearch->text().trimmed();
        billsTable->setRowCount(0);
        int row = 0;
        for(auto &b : system.bills){
            if(!filter.isEmpty()){
                if(!QString::number(b.id).contains(filter) && !QString::number(b.patientId).contains(filter)) continue;
            }
            billsTable->insertRow(row);
            billsTable->setItem(row,0,new QTableWidgetItem(QString::number(b.id)));
            billsTable->setItem(row,1,new QTableWidgetItem(QString::number(b.patientId)));
            billsTable->setItem(row,2,new QTableWidgetItem(QString::number(b.consultation)));
            billsTable->setItem(row,3,new QTableWidgetItem(QString::number(b.medicine)));
            billsTable->setItem(row,4,new QTableWidgetItem(QString::number(b.lab)));
            row++;
        }
    });

    connect(genBtn, &QPushButton::clicked, this, [this](){ showBillForm(); });
    connect(editBtn, &QPushButton::clicked, this, [this](){
        auto items = billsTable->selectedItems();
        if(items.isEmpty()){ showNotification("Select a bill to update.", "Please choose a row first."); return; }
        int id = billsTable->item(items.first()->row(), 0)->text().toInt();
        for(auto &b : system.bills){ if(b.id == id){ showBillForm(&b); break; }}
    });
    connect(delBtn, &QPushButton::clicked, this, [this](){
        auto items = billsTable->selectedItems();
        if(items.isEmpty()){ showNotification("Select bill", "Please choose a row first."); return; }
        int id = billsTable->item(items.first()->row(), 0)->text().toInt();
        if(!confirmAction("Delete Bill", "Delete selected bill record?")) return;
        if(system.deleteBill(id)){
            system.saveAll("data/");
            refreshBillsTable();
            refreshDashboard();
            showNotification("Bill Deleted", "Bill deleted successfully.");
        }
    });

    return w;
}

QWidget* MainWindow::createReportsPage(){
    QWidget* w = new QWidget();
    QVBoxLayout* l = new QVBoxLayout(w);
    QLabel* title = new QLabel("Reports");
    title->setStyleSheet("font-size:24px;font-weight:bold;");
    l->addWidget(title);

    QLabel* reportText = new QLabel();
    reportText->setObjectName("reportsText");
    reportText->setWordWrap(true);
    reportText->setStyleSheet("font-size:14px; color:#DDD; padding:14px; background:rgba(255,255,255,0.04); border-radius:12px;");
    l->addWidget(reportText);

    QLabel* chartBanner = new QLabel("Live report charts are shown on the dashboard.");
    chartBanner->setStyleSheet("color:#AAA; padding:8px;");
    l->addWidget(chartBanner);
    l->addStretch();
    return w;
}

QWidget* MainWindow::createOOPPage(){
    QWidget* w = new QWidget();
    QVBoxLayout* l = new QVBoxLayout(w);
    QLabel* title = new QLabel("OOP Concepts Used");
    title->setStyleSheet("font-size:24px;font-weight:bold;");
    l->addWidget(title);

    QTextBrowser* browser = new QTextBrowser();
    browser->setOpenExternalLinks(false);
    browser->setStyleSheet("background:rgba(255,255,255,0.05); color:#EEE; border-radius:12px; padding:14px;");
    browser->setPlainText(
        "Classes & Objects\n"
        "- Person, Patient, Doctor, Appointment, Bill, HospitalSystem\n\n"
        "Inheritance\n"
        "- Person is an abstract base class. Patient and Doctor inherit from Person.\n\n"
        "Polymorphism\n"
        "- Person* ptr; ptr = new Patient(); ptr->displayDetails(); ptr = new Doctor(); ptr->displayDetails();\n\n"
        "Abstract Classes\n"
        "- Person declares virtual void displayDetails() = 0 and is implemented by derived classes.\n\n"
        "Constructor / Destructor\n"
        "- All classes log creation and destruction to the console for demonstration.\n\n"
        "Operator Overloading\n"
        "- Bill operator+(const Bill& other) and bool operator>(const Bill& other) are implemented.\n\n"
        "Function Overloading\n"
        "- searchPatient(int id) / searchPatient(string name) and addDoctor(...) overloads exist.\n\n"
        "Dynamic Memory\n"
        "- Patients and Doctors are allocated with new and deleted in HospitalSystem destructor.\n\n"
        "Exception Handling\n"
        "- Invalid patient/doctor IDs, ages, negative bill amounts, and invalid appointment dates are handled.\n\n"
        "File Handling\n"
        "- Patient, doctor, appointment, and bill records are persisted to data/*.txt and loaded on startup."
    );
    l->addWidget(browser);
    return w;
}

void MainWindow::refreshDashboard(){
    QWidget* dashboard = stack->widget(0);
    QLabel* summaryLabel = dashboard->findChild<QLabel*>("dashboardSummary");
    if(summaryLabel){
        int totalPatients = system.patients.size();
        int totalDoctors = system.doctors.size();
        int totalAppointments = system.appointments.size();
        int pendingBills = 0;
        double totalRevenue = 0.0;
        for(auto &b : system.bills){ totalRevenue += b.total(); }
        for(auto &a : system.appointments){ if(a.status != "Cancelled") pendingBills++; }
        summaryLabel->setText(QString("Total Patients: %1\nTotal Doctors: %2\nToday's Appointments: %3\nPending Bills: %4\nTotal Revenue: $%5")
                              .arg(totalPatients).arg(totalDoctors).arg(totalAppointments).arg(pendingBills).arg(totalRevenue, 0, 'f', 2));
    }

    auto updateSeries = [&](QtCharts::QChartView* view, QtCharts::QChart* chart){
        view->setChart(chart);
        view->setRenderHint(QPainter::Antialiasing);
    };

    {
        auto* chart = new QtCharts::QChart();
        chart->setTitle("Patient Gender Distribution");
        QtCharts::QPieSeries* series = new QtCharts::QPieSeries();
        int male=0, female=0, other=0;
        for(auto p : system.patients){
            QString gender = QString::fromStdString(p->gender).toLower();
            if(gender.contains("m")) male++; else if(gender.contains("f")) female++; else other++;
        }
        if(male) series->append("Male", male);
        if(female) series->append("Female", female);
        if(other) series->append("Other", other);
        if(series->count() == 0) series->append("Empty", 1);
        chart->addSeries(series);
        updateSeries(patientChartView, chart);
    }

    {
        auto* chart = new QtCharts::QChart();
        chart->setTitle("Appointment Status Breakdown");
        QtCharts::QBarSet* set = new QtCharts::QBarSet("Appointments");
        QStringList categories;
        QStringList statusNames{"Scheduled","Rescheduled","Cancelled"};
        for(const QString& status : statusNames){
            int count = 0;
            for(auto &a : system.appointments){ if(QString::fromStdString(a.status).compare(status, Qt::CaseInsensitive)==0) count++; }
            *set << count;
            categories << status;
        }
        auto* series = new QtCharts::QBarSeries();
        series->append(set);
        chart->addSeries(series);
        auto* axisX = new QtCharts::QBarCategoryAxis();
        axisX->append(categories);
        chart->addAxis(axisX, Qt::AlignBottom);
        series->attachAxis(axisX);
        auto* axisY = new QtCharts::QValueAxis();
        chart->addAxis(axisY, Qt::AlignLeft);
        series->attachAxis(axisY);
        updateSeries(appointmentChartView, chart);
    }

    {
        auto* chart = new QtCharts::QChart();
        chart->setTitle("Revenue Trend by Bill");
        QtCharts::QLineSeries* series = new QtCharts::QLineSeries();
        double cumulative = 0.0;
        int index = 1;
        for(auto &b : system.bills){ cumulative += b.total(); series->append(index++, cumulative); }
        if(series->count() == 0) series->append(0, 0);
        chart->addSeries(series);
        auto* axisX = new QtCharts::QValueAxis(); axisX->setTitleText("Bill #"); axisX->setLabelFormat("%d");
        auto* axisY = new QtCharts::QValueAxis(); axisY->setTitleText("Revenue");
        chart->addAxis(axisX, Qt::AlignBottom);
        chart->addAxis(axisY, Qt::AlignLeft);
        series->attachAxis(axisX);
        series->attachAxis(axisY);
        updateSeries(revenueChartView, chart);
    }
}

void MainWindow::refreshPatientsTable(const QString& filter){
    patientsTable->setRowCount(0);
    auto matched = filter.trimmed().isEmpty() ? system.patients : system.searchPatientsByName(filter.toStdString());
    int r = 0;
    for(auto p : matched){
        if(!filter.trimmed().isEmpty() && QString::number(p->id).contains(filter)){}
        patientsTable->insertRow(r);
        patientsTable->setItem(r,0,new QTableWidgetItem(QString::number(p->id)));
        patientsTable->setItem(r,1,new QTableWidgetItem(QString::fromStdString(p->name)));
        patientsTable->setItem(r,2,new QTableWidgetItem(QString::number(p->age)));
        patientsTable->setItem(r,3,new QTableWidgetItem(QString::fromStdString(p->gender)));
        patientsTable->setItem(r,4,new QTableWidgetItem(QString::fromStdString(p->contact)));
        patientsTable->setItem(r,5,new QTableWidgetItem(QString::fromStdString(p->disease)));
        patientsTable->setItem(r,6,new QTableWidgetItem(QString::number(p->assignedDoctorId)));
        r++;
    }
}

void MainWindow::refreshDoctorsTable(const QString& filter){
    doctorsTable->setRowCount(0);
    QVector<Doctor*> matched;
    QString text = filter.trimmed();
    if(text.isEmpty()){
        matched = QVector<Doctor*>::fromList(QList<Doctor*>::fromVector(QVector<Doctor*>::fromStdVector(system.doctors)));
    } else {
        if(text.toInt() > 0){
            Doctor* d = system.searchDoctor(text.toInt());
            if(d) matched.append(d);
        }
        auto bySpec = system.searchDoctorsBySpecialization(text.toStdString());
        for(auto d : bySpec) if(!matched.contains(d)) matched.append(d);
    }
    int r = 0;
    for(auto d : matched){
        doctorsTable->insertRow(r);
        doctorsTable->setItem(r,0,new QTableWidgetItem(QString::number(d->id)));
        doctorsTable->setItem(r,1,new QTableWidgetItem(QString::fromStdString(d->name)));
        doctorsTable->setItem(r,2,new QTableWidgetItem(QString::fromStdString(d->specialization)));
        doctorsTable->setItem(r,3,new QTableWidgetItem(QString::number(d->experience)));
        doctorsTable->setItem(r,4,new QTableWidgetItem(QString::fromStdString(d->availability)));
        doctorsTable->setItem(r,5,new QTableWidgetItem(QString::number(d->age)));
        doctorsTable->setItem(r,6,new QTableWidgetItem(QString::fromStdString(d->gender + " / " + d->contact)));
        r++;
    }
}

void MainWindow::refreshAppointmentsTable(){
    appointmentsTable->setRowCount(0);
    int r=0;
    for(auto &a: system.appointments){
        appointmentsTable->insertRow(r);
        appointmentsTable->setItem(r,0,new QTableWidgetItem(QString::number(a.id)));
        appointmentsTable->setItem(r,1,new QTableWidgetItem(QString::number(a.patientId)));
        appointmentsTable->setItem(r,2,new QTableWidgetItem(QString::number(a.doctorId)));
        appointmentsTable->setItem(r,3,new QTableWidgetItem(QString::fromStdString(a.dateTime)));
        appointmentsTable->setItem(r,4,new QTableWidgetItem(QString::fromStdString(a.status)));
        r++;
    }
}

void MainWindow::refreshBillsTable(){
    billsTable->setRowCount(0);
    int r=0;
    for(auto &b: system.bills){
        billsTable->insertRow(r);
        billsTable->setItem(r,0,new QTableWidgetItem(QString::number(b.id)));
        billsTable->setItem(r,1,new QTableWidgetItem(QString::number(b.patientId)));
        billsTable->setItem(r,2,new QTableWidgetItem(QString::number(b.consultation)));
        billsTable->setItem(r,3,new QTableWidgetItem(QString::number(b.medicine)));
        billsTable->setItem(r,4,new QTableWidgetItem(QString::number(b.lab)));
        r++;
    }
}

void MainWindow::refreshReports(){
    QWidget* reportPage = stack->widget(5);
    QLabel* reportText = reportPage->findChild<QLabel*>("reportsText");
    if(reportText){
        int totalPatients = system.patients.size();
        int ageSum = 0;
        int male=0, female=0;
        for(auto p : system.patients){ ageSum += p->age; QString gender = QString::fromStdString(p->gender).toLower(); if(gender.contains("f")) female++; else if(gender.contains("m")) male++; }
        double avgAge = totalPatients ? double(ageSum) / totalPatients : 0.0;
        QMap<QString,int> specializationCount;
        QMap<QString,int> availabilityCount;
        for(auto d : system.doctors){ specializationCount[QString::fromStdString(d->specialization)]++; availabilityCount[QString::fromStdString(d->availability)]++; }
        int totalAppointments = system.appointments.size();
        int daily = 0;
        for(auto &a : system.appointments){ if(a.dateTime.find("2026-06-24") != string::npos) daily++; }
        double totalRevenue = 0.0;
        for(auto &b : system.bills) totalRevenue += b.total();
        Bill highest = system.getHighestBill();

        QString summary;
        summary += QString("Patient Report:\n- Total Patients: %1\n- Average Age: %2\n- Male: %3, Female: %4\n\n").arg(totalPatients).arg(avgAge,0,'f',1).arg(male).arg(female);
        summary += "Doctor Report:\n";
        for(auto spec : specializationCount.keys()) summary += QString("- %1: %2\n").arg(spec).arg(specializationCount[spec]);
        summary += "\nAvailability:\n";
        for(auto avail : availabilityCount.keys()) summary += QString("- %1: %2\n").arg(avail).arg(availabilityCount[avail]);
        summary += QString("\nAppointment Report:\n- Total Appointments: %1\n- Today: %2\n\n").arg(totalAppointments).arg(daily);
        summary += QString("Revenue Report:\n- Total Revenue: $%1\n- Highest Bill: $%2\n").arg(totalRevenue,0,'f',2).arg(highest.total(),0,'f',2);
        reportText->setText(summary);
    }
}

bool MainWindow::confirmAction(const QString& title, const QString& text){
    return QMessageBox::question(this, title, text, QMessageBox::Yes|QMessageBox::No) == QMessageBox::Yes;
}

void MainWindow::showNotification(const QString& title, const QString& text){
    statusLabel->setText(text);
    QMessageBox::information(this, title, text);
}

void MainWindow::showPatientForm(Patient* existing){
    QDialog dialog(this);
    dialog.setWindowTitle(existing ? "Edit Patient" : "Add Patient");
    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    QFormLayout* form = new QFormLayout();
    QSpinBox* idEdit = new QSpinBox(); idEdit->setRange(1, 1000000);
    QLineEdit* nameEdit = new QLineEdit();
    QSpinBox* ageEdit = new QSpinBox(); ageEdit->setRange(1, 200);
    QLineEdit* genderEdit = new QLineEdit();
    QLineEdit* contactEdit = new QLineEdit();
    QLineEdit* diseaseEdit = new QLineEdit();
    QSpinBox* doctorIdEdit = new QSpinBox(); doctorIdEdit->setRange(0, 1000000);
    form->addRow("ID:", idEdit);
    form->addRow("Name:", nameEdit);
    form->addRow("Age:", ageEdit);
    form->addRow("Gender:", genderEdit);
    form->addRow("Contact:", contactEdit);
    form->addRow("Disease:", diseaseEdit);
    form->addRow("Doctor ID:", doctorIdEdit);
    layout->addLayout(form);
    if(existing){
        idEdit->setValue(existing->id); idEdit->setEnabled(false);
        nameEdit->setText(QString::fromStdString(existing->name));
        ageEdit->setValue(existing->age);
        genderEdit->setText(QString::fromStdString(existing->gender));
        contactEdit->setText(QString::fromStdString(existing->contact));
        diseaseEdit->setText(QString::fromStdString(existing->disease));
        doctorIdEdit->setValue(existing->assignedDoctorId);
    }
    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if(dialog.exec() != QDialog::Accepted) return;

    try{
        int id = idEdit->value();
        std::string name = nameEdit->text().trimmed().toStdString();
        int age = ageEdit->value();
        std::string gender = genderEdit->text().trimmed().toStdString();
        std::string contact = contactEdit->text().trimmed().toStdString();
        std::string disease = diseaseEdit->text().trimmed().toStdString();
        int did = doctorIdEdit->value();
        if(existing){
            Patient updated(id, name, age, gender, contact, disease, did);
            system.updatePatient(id, updated);
            showNotification("Patient Updated", "Patient record updated successfully.");
        } else {
            Patient* p = new Patient(id, name, age, gender, contact, disease, did);
            system.addPatient(p);
            showNotification("Patient Added", "Patient added successfully.");
        }
        system.saveAll("data/");
        refreshPatientsTable(patientSearchEdit->text());
        refreshDashboard();
        Doctor* rec = system.recommendDoctor(disease);
        if(rec){
            showNotification("Doctor Recommendation", QString::fromStdString("Recommended: " + rec->name + " (" + rec->specialization + ")"));
        }
    } catch(std::exception &ex){
        QMessageBox::critical(this, "Error", ex.what());
    }
}

void MainWindow::showDoctorForm(Doctor* existing){
    QDialog dialog(this);
    dialog.setWindowTitle(existing ? "Edit Doctor" : "Add Doctor");
    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    QFormLayout* form = new QFormLayout();
    QSpinBox* idEdit = new QSpinBox(); idEdit->setRange(1, 1000000);
    QLineEdit* nameEdit = new QLineEdit();
    QLineEdit* specializationEdit = new QLineEdit();
    QSpinBox* expEdit = new QSpinBox(); expEdit->setRange(0, 100);
    QLineEdit* availabilityEdit = new QLineEdit();
    QSpinBox* ageEdit = new QSpinBox(); ageEdit->setRange(1, 200);
    QLineEdit* genderEdit = new QLineEdit();
    QLineEdit* contactEdit = new QLineEdit();
    form->addRow("ID:", idEdit);
    form->addRow("Name:", nameEdit);
    form->addRow("Specialization:", specializationEdit);
    form->addRow("Experience:", expEdit);
    form->addRow("Availability:", availabilityEdit);
    form->addRow("Age:", ageEdit);
    form->addRow("Gender:", genderEdit);
    form->addRow("Contact:", contactEdit);
    layout->addLayout(form);
    if(existing){
        idEdit->setValue(existing->id); idEdit->setEnabled(false);
        nameEdit->setText(QString::fromStdString(existing->name));
        specializationEdit->setText(QString::fromStdString(existing->specialization));
        expEdit->setValue(existing->experience);
        availabilityEdit->setText(QString::fromStdString(existing->availability));
        ageEdit->setValue(existing->age);
        genderEdit->setText(QString::fromStdString(existing->gender));
        contactEdit->setText(QString::fromStdString(existing->contact));
    }
    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if(dialog.exec() != QDialog::Accepted) return;

    try{
        int id = idEdit->value();
        std::string name = nameEdit->text().trimmed().toStdString();
        std::string specialization = specializationEdit->text().trimmed().toStdString();
        int experience = expEdit->value();
        std::string availability = availabilityEdit->text().trimmed().toStdString();
        int age = ageEdit->value();
        std::string gender = genderEdit->text().trimmed().toStdString();
        std::string contact = contactEdit->text().trimmed().toStdString();
        if(existing){
            Doctor updated(id, name, age, gender, contact, specialization, experience, availability);
            system.updateDoctor(id, updated);
            showNotification("Doctor Updated", "Doctor record updated successfully.");
        } else {
            Doctor* d = new Doctor(id, name, age, gender, contact, specialization, experience, availability);
            system.addDoctor(d);
            showNotification("Doctor Added", "Doctor added successfully.");
        }
        system.saveAll("data/");
        refreshDoctorsTable(doctorSearchEdit->text());
        refreshDashboard();
    } catch(std::exception &ex){
        QMessageBox::critical(this, "Error", ex.what());
    }
}

void MainWindow::showAppointmentForm(Appointment* existing){
    QDialog dialog(this);
    dialog.setWindowTitle(existing ? "Update Appointment" : "Book Appointment");
    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    QFormLayout* form = new QFormLayout();
    QSpinBox* idEdit = new QSpinBox(); idEdit->setRange(1, 1000000);
    QSpinBox* patientEdit = new QSpinBox(); patientEdit->setRange(1, 1000000);
    QSpinBox* doctorEdit = new QSpinBox(); doctorEdit->setRange(1, 1000000);
    QLineEdit* dateEdit = new QLineEdit();
    QLineEdit* statusEdit = new QLineEdit("Scheduled");
    form->addRow("Appointment ID:", idEdit);
    form->addRow("Patient ID:", patientEdit);
    form->addRow("Doctor ID:", doctorEdit);
    form->addRow("Date & Time:", dateEdit);
    form->addRow("Status:", statusEdit);
    layout->addLayout(form);
    if(existing){
        idEdit->setValue(existing->id); idEdit->setEnabled(false);
        patientEdit->setValue(existing->patientId);
        doctorEdit->setValue(existing->doctorId);
        dateEdit->setText(QString::fromStdString(existing->dateTime));
        statusEdit->setText(QString::fromStdString(existing->status));
    }
    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if(dialog.exec() != QDialog::Accepted) return;

    try{
        int id = idEdit->value();
        int pid = patientEdit->value();
        int did = doctorEdit->value();
        std::string dateTime = dateEdit->text().trimmed().toStdString();
        std::string status = statusEdit->text().trimmed().toStdString();
        if(existing){
            Appointment updated(id, pid, did, dateTime, status);
            system.updateAppointment(id, updated);
            showNotification("Appointment Updated", "Appointment updated successfully.");
        } else {
            system.addAppointment(Appointment(id, pid, did, dateTime, status));
            showNotification("Appointment Booked", "Appointment booked successfully.");
        }
        system.saveAll("data/");
        refreshAppointmentsTable();
        refreshDashboard();
    } catch(std::exception &ex){
        QMessageBox::critical(this, "Error", ex.what());
    }
}

void MainWindow::showBillForm(Bill* existing){
    QDialog dialog(this);
    dialog.setWindowTitle(existing ? "Update Bill" : "Generate Bill");
    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    QFormLayout* form = new QFormLayout();
    QSpinBox* idEdit = new QSpinBox(); idEdit->setRange(1, 1000000);
    QSpinBox* patientEdit = new QSpinBox(); patientEdit->setRange(1, 1000000);
    QDoubleSpinBox* consultEdit = new QDoubleSpinBox(); consultEdit->setRange(0.0, 1000000.0); consultEdit->setDecimals(2);
    QDoubleSpinBox* medEdit = new QDoubleSpinBox(); medEdit->setRange(0.0, 1000000.0); medEdit->setDecimals(2);
    QDoubleSpinBox* labEdit = new QDoubleSpinBox(); labEdit->setRange(0.0, 1000000.0); labEdit->setDecimals(2);
    form->addRow("Bill ID:", idEdit);
    form->addRow("Patient ID:", patientEdit);
    form->addRow("Consultation:", consultEdit);
    form->addRow("Medicine:", medEdit);
    form->addRow("Lab:", labEdit);
    layout->addLayout(form);
    if(existing){
        idEdit->setValue(existing->id); idEdit->setEnabled(false);
        patientEdit->setValue(existing->patientId);
        consultEdit->setValue(existing->consultation);
        medEdit->setValue(existing->medicine);
        labEdit->setValue(existing->lab);
    }
    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if(dialog.exec() != QDialog::Accepted) return;

    try{
        int id = idEdit->value();
        int pid = patientEdit->value();
        double consultation = consultEdit->value();
        double medicine = medEdit->value();
        double lab = labEdit->value();
        if(existing){
            Bill updated(id, pid, consultation, medicine, lab);
            system.updateBill(id, updated);
            showNotification("Bill Updated", "Bill updated successfully.");
        } else {
            Bill bill(id, pid, consultation, medicine, lab);
            system.addBill(bill);
            showNotification("Bill Generated", QString("Total: $")+QString::number(bill.total()));
        }
        system.saveAll("data/");
        refreshBillsTable();
        refreshDashboard();
    } catch(std::exception &ex){
        QMessageBox::critical(this, "Error", ex.what());
    }
}
