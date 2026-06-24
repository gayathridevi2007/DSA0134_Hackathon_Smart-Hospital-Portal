#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QStackedWidget>
#include <QLabel>
#include <QLineEdit>
#include <QtCharts/QChartView>
#include "include/HospitalSystem.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(const QString& role = "Admin", QWidget* parent = nullptr);
    ~MainWindow();
private:
    HospitalSystem system;
    QString userRole;

    QWidget* createDashboard();
    QWidget* createPatientsPage();
    QWidget* createDoctorsPage();
    QWidget* createAppointmentsPage();
    QWidget* createBillingPage();
    QWidget* createReportsPage();
    QWidget* createOOPPage();

    QTableWidget* patientsTable;
    QTableWidget* doctorsTable;
    QTableWidget* appointmentsTable;
    QTableWidget* billsTable;
    QStackedWidget* stack;
    QLabel* statusLabel;
    QLineEdit* patientSearchEdit;
    QLineEdit* doctorSearchEdit;
    QtCharts::QChartView* patientChartView;
    QtCharts::QChartView* revenueChartView;
    QtCharts::QChartView* appointmentChartView;

    void refreshDashboard();
    void refreshPatientsTable(const QString& filter = "");
    void refreshDoctorsTable(const QString& filter = "");
    void refreshAppointmentsTable();
    void refreshBillsTable();
    void refreshReports();

    void showNotification(const QString& title, const QString& text);
    bool confirmAction(const QString& title, const QString& text);
    void showPatientForm(Patient* existing = nullptr);
    void showDoctorForm(Doctor* existing = nullptr);
    void showAppointmentForm(Appointment* existing = nullptr);
    void showBillForm(Bill* existing = nullptr);
};
