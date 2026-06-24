#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <thread>
#include "include/HospitalSystem.h"

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32")
using socklen_t = int;
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

static const int SERVER_PORT = 8080;
static const std::string WEB_ROOT = "web";

#if defined(_WIN32)
void initializeSockets() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        throw std::runtime_error("WSAStartup failed");
    }
}

void cleanupSockets() {
    WSACleanup();
}

void closeSocket(int s) {
    closesocket(s);
}
#else
void initializeSockets() {}
void cleanupSockets() {}
void closeSocket(int s) {
    close(s);
}
#endif

std::string htmlEscape(const std::string& value) {
    std::string escaped;
    for (char c : value) {
        switch (c) {
            case '&': escaped += "&amp;"; break;
            case '<': escaped += "&lt;"; break;
            case '>': escaped += "&gt;"; break;
            case '"': escaped += "&quot;"; break;
            case '\'': escaped += "&#39;"; break;
            default: escaped += c; break;
        }
    }
    return escaped;
}

std::string jsonEscape(const std::string& value) {
    std::string escaped;
    for (char c : value) {
        switch (c) {
            case '\\': escaped += "\\\\"; break;
            case '"': escaped += "\\\""; break;
            case '\b': escaped += "\\b"; break;
            case '\f': escaped += "\\f"; break;
            case '\n': escaped += "\\n"; break;
            case '\r': escaped += "\\r"; break;
            case '\t': escaped += "\\t"; break;
            default: escaped += c; break;
        }
    }
    return escaped;
}

std::string extractJsonValue(const std::string& body, const std::string& key) {
    std::string needle = "\"" + key + "\"";
    size_t pos = body.find(needle);
    if (pos == std::string::npos) return "";
    pos = body.find(':', pos);
    if (pos == std::string::npos) return "";
    pos++;
    while (pos < body.size() && isspace((unsigned char)body[pos])) pos++;
    if (pos >= body.size()) return "";
    if (body[pos] == '"') {
        size_t end = body.find('"', pos + 1);
        if (end == std::string::npos) return "";
        return body.substr(pos + 1, end - pos - 1);
    }
    size_t end = pos;
    while (end < body.size() && body[end] != ',' && body[end] != '}' && !isspace((unsigned char)body[end])) end++;
    return body.substr(pos, end - pos);
}

int toInt(const std::string& value) {
    try { return std::stoi(value); } catch (...) { return 0; }
}

double toDouble(const std::string& value) {
    try { return std::stod(value); } catch (...) { return 0.0; }
}

std::string makeJsonObject(const std::vector<std::string>& fields) {
    std::ostringstream out;
    out << "{";
    for (size_t i = 0; i < fields.size(); ++i) {
        out << fields[i];
        if (i + 1 < fields.size()) out << ",";
    }
    out << "}";
    return out.str();
}

std::string patientToJson(Patient* p) {
    return makeJsonObject({
        "\"id\":" + std::to_string(p->id),
        "\"name\":\"" + jsonEscape(p->name) + "\"",
        "\"age\":" + std::to_string(p->age),
        "\"gender\":\"" + jsonEscape(p->gender) + "\"",
        "\"contact\":\"" + jsonEscape(p->contact) + "\"",
        "\"disease\":\"" + jsonEscape(p->disease) + "\"",
        "\"assignedDoctorId\":" + std::to_string(p->assignedDoctorId)
    });
}

std::string doctorToJson(Doctor* d) {
    return makeJsonObject({
        "\"id\":" + std::to_string(d->id),
        "\"name\":\"" + jsonEscape(d->name) + "\"",
        "\"age\":" + std::to_string(d->age),
        "\"gender\":\"" + jsonEscape(d->gender) + "\"",
        "\"contact\":\"" + jsonEscape(d->contact) + "\"",
        "\"specialization\":\"" + jsonEscape(d->specialization) + "\"",
        "\"experience\":" + std::to_string(d->experience),
        "\"availability\":\"" + jsonEscape(d->availability) + "\""
    });
}

std::string appointmentToJson(const Appointment& a) {
    return makeJsonObject({
        "\"id\":" + std::to_string(a.id),
        "\"patientId\":" + std::to_string(a.patientId),
        "\"doctorId\":" + std::to_string(a.doctorId),
        "\"dateTime\":\"" + jsonEscape(a.dateTime) + "\"",
        "\"status\":\"" + jsonEscape(a.status) + "\""
    });
}

std::string billToJson(const Bill& b) {
    return makeJsonObject({
        "\"id\":" + std::to_string(b.id),
        "\"patientId\":" + std::to_string(b.patientId),
        "\"consultation\":" + std::to_string(b.consultation),
        "\"medicine\":" + std::to_string(b.medicine),
        "\"lab\":" + std::to_string(b.lab),
        "\"total\":" + std::to_string(b.total())
    });
}

std::string buildJsonArray(const std::vector<std::string>& items) {
    std::ostringstream out;
    out << "[";
    for (size_t i = 0; i < items.size(); ++i) {
        out << items[i];
        if (i + 1 < items.size()) out << ",";
    }
    out << "]";
    return out.str();
}

bool stringEndsWith(const std::string& value, const std::string& suffix) {
    if (value.size() < suffix.size()) return false;
    return value.compare(value.size() - suffix.size(), suffix.size(), suffix) == 0;
}

std::string getContentType(const std::string& path) {
    if (stringEndsWith(path, ".html")) return "text/html; charset=utf-8";
    if (stringEndsWith(path, ".css")) return "text/css; charset=utf-8";
    if (stringEndsWith(path, ".js")) return "application/javascript; charset=utf-8";
    if (stringEndsWith(path, ".json")) return "application/json; charset=utf-8";
    if (stringEndsWith(path, ".svg")) return "image/svg+xml";
    return "text/plain; charset=utf-8";
}

std::string loadFile(const std::filesystem::path& filePath) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file) return "";
    std::ostringstream content;
    content << file.rdbuf();
    return content.str();
}

std::string makeHttpResponse(int code, const std::string& status, const std::string& body, const std::string& contentType) {
    std::ostringstream response;
    response << "HTTP/1.1 " << code << " " << status << "\r\n";
    response << "Content-Type: " << contentType << "\r\n";
    response << "Content-Length: " << body.size() << "\r\n";
    response << "Connection: close\r\n";
    response << "Cache-Control: no-store, no-cache, must-revalidate\r\n";
    response << "\r\n";
    response << body;
    return response.str();
}

bool pathIsSafe(const std::string& requestPath) {
    return requestPath.find("..") == std::string::npos;
}

std::string makeErrorJson(int code, const std::string& message) {
    return makeJsonObject({
        "\"code\":" + std::to_string(code),
        "\"message\":\"" + jsonEscape(message) + "\""
    });
}

std::string parseRequestLine(const std::string& request, std::string& method, std::string& path, std::string& httpVersion) {
    size_t lineEnd = request.find("\r\n");
    if (lineEnd == std::string::npos) return "";
    std::string firstLine = request.substr(0, lineEnd);
    std::istringstream lineStream(firstLine);
    lineStream >> method >> path >> httpVersion;
    return firstLine;
}

struct ParsedRequest {
    std::string method;
    std::string path;
    std::string body;
    std::string accept;
};

ParsedRequest parseHttpRequest(const std::string& rawRequest) {
    ParsedRequest request;
    parseRequestLine(rawRequest, request.method, request.path, request.accept);
    size_t headerEnd = rawRequest.find("\r\n\r\n");
    if (headerEnd == std::string::npos) {
        return request;
    }
    std::string headerBlock = rawRequest.substr(0, headerEnd);
    std::istringstream headerStream(headerBlock);
    std::string line;
    while (std::getline(headerStream, line)) {
        if (line.empty() || line == "\r") continue;
        size_t colon = line.find(':');
        if (colon == std::string::npos) continue;
        std::string name = line.substr(0, colon);
        std::string value = line.substr(colon + 1);
        while (!value.empty() && isspace((unsigned char)value.front())) value.erase(value.begin());
        while (!value.empty() && isspace((unsigned char)value.back())) value.pop_back();
        if (_stricmp(name.c_str(), "Content-Length") == 0) {
            // nothing special needed here; body will already be included in rawRequest
        }
        if (_stricmp(name.c_str(), "Accept") == 0) {
            request.accept = value;
        }
    }
    request.body = rawRequest.substr(headerEnd + 4);
    return request;
}

std::string createPatientsJson(HospitalSystem& sys) {
    std::vector<std::string> items;
    for (auto patient : sys.patients) {
        items.push_back(patientToJson(patient));
    }
    return buildJsonArray(items);
}

std::string createDoctorsJson(HospitalSystem& sys) {
    std::vector<std::string> items;
    for (auto doctor : sys.doctors) {
        items.push_back(doctorToJson(doctor));
    }
    return buildJsonArray(items);
}

std::string createAppointmentsJson(HospitalSystem& sys) {
    std::vector<std::string> items;
    for (auto& appointment : sys.appointments) {
        items.push_back(appointmentToJson(appointment));
    }
    return buildJsonArray(items);
}

std::string createBillsJson(HospitalSystem& sys) {
    std::vector<std::string> items;
    for (auto& bill : sys.bills) {
        items.push_back(billToJson(bill));
    }
    return buildJsonArray(items);
}

std::string createReportsJson(HospitalSystem& sys) {
    double revenue = 0.0;
    for (auto& bill : sys.bills) revenue += bill.total();
    return makeJsonObject({
        "\"patients\":" + std::to_string(sys.patients.size()),
        "\"doctors\":" + std::to_string(sys.doctors.size()),
        "\"appointments\":" + std::to_string(sys.appointments.size()),
        "\"bills\":" + std::to_string(sys.bills.size()),
        "\"revenue\":" + std::to_string(revenue)
    });
}

std::string serviceRequest(HospitalSystem& sys, const ParsedRequest& request) {
    if (request.path.rfind("/api/", 0) == 0) {
        if (request.method == "GET") {
            if (request.path == "/api/patients") return createPatientsJson(sys);
            if (request.path == "/api/doctors") return createDoctorsJson(sys);
            if (request.path == "/api/appointments") return createAppointmentsJson(sys);
            if (request.path == "/api/bills") return createBillsJson(sys);
            if (request.path == "/api/reports") return createReportsJson(sys);
            if (request.path == "/api/status") return makeJsonObject({"\"status\":\"ok\""});
        }
        if (request.method == "POST") {
            if (request.path == "/api/patients") {
                int id = toInt(extractJsonValue(request.body, "id"));
                std::string name = extractJsonValue(request.body, "name");
                int age = toInt(extractJsonValue(request.body, "age"));
                std::string gender = extractJsonValue(request.body, "gender");
                std::string contact = extractJsonValue(request.body, "contact");
                std::string disease = extractJsonValue(request.body, "disease");
                int assignedDoctorId = toInt(extractJsonValue(request.body, "assignedDoctorId"));
                Patient* p = new Patient(id, name, age, gender, contact, disease, assignedDoctorId);
                sys.addPatient(p);
                sys.saveAll("data/");
                return patientToJson(p);
            }
            if (request.path == "/api/doctors") {
                int id = toInt(extractJsonValue(request.body, "id"));
                std::string name = extractJsonValue(request.body, "name");
                int age = toInt(extractJsonValue(request.body, "age"));
                std::string gender = extractJsonValue(request.body, "gender");
                std::string contact = extractJsonValue(request.body, "contact");
                std::string specialization = extractJsonValue(request.body, "specialization");
                int experience = toInt(extractJsonValue(request.body, "experience"));
                std::string availability = extractJsonValue(request.body, "availability");
                Doctor* d = new Doctor(id, name, age, gender, contact, specialization, experience, availability);
                sys.addDoctor(d);
                sys.saveAll("data/");
                return doctorToJson(d);
            }
            if (request.path == "/api/appointments") {
                int id = toInt(extractJsonValue(request.body, "id"));
                int patientId = toInt(extractJsonValue(request.body, "patientId"));
                int doctorId = toInt(extractJsonValue(request.body, "doctorId"));
                std::string dateTime = extractJsonValue(request.body, "dateTime");
                Appointment appt(id, patientId, doctorId, dateTime, "Scheduled");
                sys.addAppointment(appt);
                sys.saveAll("data/");
                return appointmentToJson(sys.appointments.back());
            }
            if (request.path == "/api/bills") {
                int id = toInt(extractJsonValue(request.body, "id"));
                int patientId = toInt(extractJsonValue(request.body, "patientId"));
                double consultation = toDouble(extractJsonValue(request.body, "consultation"));
                double medicine = toDouble(extractJsonValue(request.body, "medicine"));
                double lab = toDouble(extractJsonValue(request.body, "lab"));
                Bill bill(id, patientId, consultation, medicine, lab);
                sys.addBill(bill);
                sys.saveAll("data/");
                return billToJson(bill);
            }
        }
        return makeErrorJson(404, "API endpoint not found");
    }
    std::string requestedPath = request.path;
    if (requestedPath == "/") requestedPath = "/index.html";
    if (!pathIsSafe(requestedPath)) return makeErrorJson(403, "Forbidden resource");
    std::filesystem::path filePath = std::filesystem::path(WEB_ROOT) / requestedPath.substr(1);
    if (!std::filesystem::exists(filePath)) return makeErrorJson(404, "File not found");
    return loadFile(filePath);
}

std::string buildResponse(const ParsedRequest& request, const std::string& body, int& status, std::string& contentType) {
    if (request.path.rfind("/api/", 0) == 0) {
        contentType = "application/json; charset=utf-8";
    } else if (request.path == "/" || request.path.rfind("/index.html", 0) == 0 || request.path.rfind("/styles.css", 0) == 0 || request.path.rfind("/app.js", 0) == 0) {
        contentType = getContentType(request.path == "/" ? "/index.html" : request.path);
    } else {
        contentType = getContentType(request.path);
    }
    if (body.rfind("{\"code\":", 0) == 0 || body.rfind("{\"message\":", 0) == 0) {
        status = 404;
    }
    return makeHttpResponse(status, status == 200 ? "OK" : "Not Found", body, contentType);
}

int main() {
    try {
        initializeSockets();
        HospitalSystem system;
        system.loadAll("data/");

        int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
        if (serverSocket < 0) throw std::runtime_error("Could not create socket");

        sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(SERVER_PORT);

        int reuse = 1;
        setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));

        if (bind(serverSocket, (sockaddr*)&address, sizeof(address)) < 0) {
            closeSocket(serverSocket);
            throw std::runtime_error("Cannot bind socket; make sure port 8080 is free");
        }

        if (listen(serverSocket, 8) < 0) {
            closeSocket(serverSocket);
            throw std::runtime_error("Listen failed");
        }

        std::cout << "Web backend running at http://localhost:" << SERVER_PORT << "\n";
        std::cout << "Use a browser to open the creative frontend in web/index.html or visit the server root." << std::endl;

        while (true) {
            sockaddr_in clientAddr;
            socklen_t addrLen = sizeof(clientAddr);
            int clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &addrLen);
            if (clientSocket < 0) continue;

            std::string requestData;
            char buffer[8192];
            int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
            if (bytesReceived > 0) {
                requestData.append(buffer, bytesReceived);
                size_t headerEnd = requestData.find("\r\n\r\n");
                if (headerEnd != std::string::npos) {
                    auto request = parseHttpRequest(requestData);
                    std::string responseBody = serviceRequest(system, request);
                    int statusCode = responseBody.rfind("{\"code\":", 0) == 0 ? 404 : 200;
                    std::string contentType;
                    std::string response = buildResponse(request, responseBody, statusCode, contentType);
                    send(clientSocket, response.c_str(), (int)response.size(), 0);
                }
            }
            closeSocket(clientSocket);
        }

        closeSocket(serverSocket);
        cleanupSockets();
    } catch (const std::exception& ex) {
        std::cerr << "Server failed: " << ex.what() << std::endl;
        cleanupSockets();
        return 1;
    }
    return 0;
}
