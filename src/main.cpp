#include <cmath>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// Weight ki unit type mein hi likhi hai (assumption: kilogram)
struct Kilograms { double value; };

enum class Priority { Low, Medium, High };

class Vehicle {
public:
    explicit Vehicle(Kilograms capacity) : capacity_(capacity) {}
    Kilograms capacity() const { return capacity_; }
    bool canCarry(Kilograms load) const { return load.value <= capacity_.value; }
private:
    Kilograms capacity_;
};

class Shipment {
public:
    Shipment(std::string id, std::string zone, Kilograms weight, Priority priority)
        : id_(id), zone_(zone), weight_(weight), priority_(priority) {}
    const std::string& id() const { return id_; }
    const std::string& zone() const { return zone_; }
    Kilograms weight() const { return weight_; }
    Priority priority() const { return priority_; }
private:
    std::string id_, zone_;
    Kilograms weight_;
    Priority priority_;
};

std::string trim(const std::string& s) {
    const auto a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    return s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}

// Simple CSV split: quoted commas support nahi hai
std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> out;
    std::size_t start = 0, comma;
    while ((comma = line.find(',', start)) != std::string::npos) {
        out.push_back(trim(line.substr(start, comma - start)));
        start = comma + 1;
    }
    out.push_back(trim(line.substr(start)));
    return out;
}

bool positiveNumber(const std::string& text, double& out) {
    try {
        std::size_t used = 0;
        out = std::stod(text, &used);
        return used == text.size() && std::isfinite(out) && out > 0;
    } catch (const std::exception&) {
        return false;
    }
}

bool parsePriority(const std::string& text, Priority& out) {
    if (text == "low") out = Priority::Low;
    else if (text == "medium") out = Priority::Medium;
    else if (text == "high") out = Priority::High;
    else return false;
    return true;
}

// Khali string matlab row sahi hai
std::string checkRow(const std::vector<std::string>& f, const std::set<std::string>& seen) {
    if (f.size() != 5) return "expected 5 fields";
    for (const auto& value : f)
        if (value.empty()) return "missing value";
    if (seen.count(f[0])) return "duplicate shipment_id";
    double weight = 0, capacity = 0;
    Priority priority;
    if (!positiveNumber(f[2], weight)) return "weight must be a positive number";
    if (!parsePriority(f[3], priority)) return "priority must be low/medium/high";
    if (!positiveNumber(f[4], capacity)) return "vehicle_capacity must be a positive number";
    if (!Vehicle(Kilograms{capacity}).canCarry(Kilograms{weight})) return "weight exceeds vehicle_capacity";
    return "";
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: shipments <input.csv> <output.csv>\n";
        return 1;
    }
    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "ERROR: cannot open input file\n";
        return 1;
    }
    std::string line;
    const std::vector<std::string> header =
        {"shipment_id", "zone", "weight", "priority", "vehicle_capacity"};
    if (!std::getline(in, line) || split(line) != header) {
        std::cerr << "ERROR: empty file or wrong header\n";
        return 1;
    }

    std::vector<Shipment> shipments;
    std::set<std::string> seen;
    std::ostringstream report;
    int rows = 0, rejected = 0, lineNo = 1;

    while (std::getline(in, line)) {
        ++lineNo;
        if (trim(line).empty()) continue;
        ++rows;
        const auto f = split(line);
        const std::string error = checkRow(f, seen);
        report << lineNo << ',' << f[0] << ','
               << (error.empty() ? "VALID" : "REJECTED") << ',' << error << '\n';
        if (!error.empty()) { ++rejected; continue; }
        Priority priority;
        parsePriority(f[3], priority);
        seen.insert(f[0]);
        shipments.emplace_back(f[0], f[1], Kilograms{std::stod(f[2])}, priority);
    }
    if (rows == 0) {
        std::cerr << "ERROR: no shipment records\n";
        return 1;
    }
    std::ofstream out(argv[2]);
    out << "line,shipment_id,status,reason\n" << report.str();
    if (!out) {
        std::cerr << "ERROR: cannot write output file\n";
        return 1;
    }
    std::cout << "Rows: " << rows << ", valid: " << shipments.size()
              << ", rejected: " << rejected << '\n';
}
