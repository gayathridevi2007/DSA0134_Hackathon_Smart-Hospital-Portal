const api = {
    patients: '/api/patients',
    doctors: '/api/doctors',
    appointments: '/api/appointments',
    bills: '/api/bills',
    reports: '/api/reports'
};

const tabs = document.querySelectorAll('.tab-button');
const panels = document.querySelectorAll('.panel');
const showMessage = (message) => alert(message);

function setActivePanel(name) {
    tabs.forEach(btn => btn.classList.toggle('active', btn.dataset.panel === name));
    panels.forEach(panel => panel.classList.toggle('active', panel.id === name));
}

tabs.forEach(button => {
    button.addEventListener('click', () => setActivePanel(button.dataset.panel));
});

async function fetchData(url, options = {}) {
    try {
        const res = await fetch(url, options);
        if (!res.ok) throw new Error(`Request failed: ${res.status}`);
        return res.json();
    } catch (error) {
        showMessage(error.message);
        return null;
    }
}

function renderList(containerId, items, renderRow) {
    const container = document.getElementById(containerId);
    container.innerHTML = items.length ? items.map(renderRow).join('') : '<div class="card-item"><p>No records available.</p></div>';
}

function patientRow(patient) {
    return `<div class="card-item"><h3>${patient.name}</h3><p>ID: ${patient.id} · Age: ${patient.age} · Gender: ${patient.gender}</p><p>Disease: ${patient.disease}</p><p>Doctor ID: ${patient.assignedDoctorId}</p></div>`;
}

function doctorRow(doctor) {
    return `<div class="card-item"><h3>${doctor.name}</h3><p>ID: ${doctor.id} · Specialization: ${doctor.specialization}</p><p>Experience: ${doctor.experience} years · Availability: ${doctor.availability}</p></div>`;
}

function appointmentRow(appointment) {
    return `<div class="card-item"><h3>Appointment #${appointment.id}</h3><p>Patient: ${appointment.patientId} · Doctor: ${appointment.doctorId}</p><p>${appointment.dateTime} · Status: ${appointment.status}</p></div>`;
}

function billRow(bill) {
    return `<div class="card-item"><h3>Bill #${bill.id}</h3><p>Patient: ${bill.patientId}</p><p>Consultation: $${bill.consultation.toFixed(2)} · Medicine: $${bill.medicine.toFixed(2)}</p><p>Lab: $${bill.lab.toFixed(2)} · Total: $${bill.total.toFixed(2)}</p></div>`;
}

function updateReports(data) {
    const output = document.getElementById('report-output');
    output.innerHTML = `
        <div class="report-block"><h4>Patients</h4><p>${data.patients}</p></div>
        <div class="report-block"><h4>Doctors</h4><p>${data.doctors}</p></div>
        <div class="report-block"><h4>Appointments</h4><p>${data.appointments}</p></div>
        <div class="report-block"><h4>Bills</h4><p>${data.bills}</p></div>
        <div class="report-block"><h4>Revenue</h4><p>$${data.revenue.toFixed(2)}</p></div>
    `;
}

async function refreshAll() {
    const [patients, doctors, appointments, bills, reports] = await Promise.all([
        fetchData(api.patients),
        fetchData(api.doctors),
        fetchData(api.appointments),
        fetchData(api.bills),
        fetchData(api.reports)
    ]);
    if (patients) renderList('patient-list', patients, patientRow);
    if (doctors) renderList('doctor-list', doctors, doctorRow);
    if (appointments) renderList('appointment-list', appointments, appointmentRow);
    if (bills) renderList('bill-list', bills, billRow);
    if (reports) updateReports(reports);
}

function formDataToJson(form) {
    const data = {};
    new FormData(form).forEach((value, key) => {
        if (value !== '') data[key] = isNaN(value) ? value : Number(value);
    });
    return JSON.stringify(data);
}

function wireForm(formId, url) {
    const form = document.getElementById(formId);
    form.addEventListener('submit', async (event) => {
        event.preventDefault();
        const json = formDataToJson(form);
        const result = await fetchData(url, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: json
        });
        if (result) {
            showMessage('Record saved successfully.');
            form.reset();
            refreshAll();
        }
    });
}

document.getElementById('refresh-reports').addEventListener('click', refreshAll);
wireForm('patient-form', api.patients);
wireForm('doctor-form', api.doctors);
wireForm('appointment-form', api.appointments);
wireForm('bill-form', api.bills);
refreshAll();
