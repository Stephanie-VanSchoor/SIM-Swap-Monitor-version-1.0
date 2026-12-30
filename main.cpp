#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Event {
    std::string timestamp;
    std::string type;
    std::string details;
};

std::string trim(std::string s) {
    const auto first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    const auto last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

std::string upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

bool parseLine(const std::string& line, Event& e) {
    std::istringstream input(line);
    if (!std::getline(input, e.timestamp, '|')) return false;
    if (!std::getline(input, e.type, '|')) return false;
    if (!std::getline(input, e.details)) e.details = "";
    e.timestamp = trim(e.timestamp);
    e.type = upper(trim(e.type));
    e.details = trim(e.details);
    return !e.timestamp.empty() && !e.type.empty();
}

bool loadEvents(const std::string& path, std::vector<Event>& events) {
    std::ifstream file(path);
    if (!file) return false;
    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        Event e;
        if (parseLine(line, e)) events.push_back(e);
        else std::cerr << "Ligne ignoree (format invalide): " << line << '\n';
    }
    return true;
}

void addEvent(const std::string& path) {
    std::string timestamp, type, details;
    std::cout << "Date/heure (ex. 2026-12-30 18:45): ";
    std::getline(std::cin, timestamp);
    std::cout << "Type (NETWORK_LOSS, CALL_DROPPED, SIM_REPLACEMENT, "
                 "PORT_OUT, BANK_ALERT, OPERATOR_CONFIRMATION): ";
    std::getline(std::cin, type);
    std::cout << "Details non sensibles (ne pas saisir de codes/mots de passe): ";
    std::getline(std::cin, details);

    std::ofstream file(path, std::ios::app);
    if (!file) {
        std::cerr << "Impossible d'ouvrir " << path << '\n';
        return;
    }
    file << trim(timestamp) << '|' << upper(trim(type)) << '|'
         << trim(details) << '\n';
    std::cout << "Evenement enregistre localement.\n";
}

int severity(const std::string& type) {
    if (type == "SIM_REPLACEMENT") return 5;
    if (type == "PORT_OUT") return 5;
    if (type == "BANK_ALERT") return 4;
    if (type == "OPERATOR_CONFIRMATION") return 0;
    if (type == "NETWORK_LOSS") return 2;
    if (type == "CALL_DROPPED") return 1;
    return 0;
}

void analyze(const std::vector<Event>& events) {
    int score = 0;
    int networkEvents = 0;
    int highRiskEvents = 0;
    bool operatorConfirmedFraud = false;

    std::cout << "\n=== EVENEMENTS ===\n";
    for (const auto& e : events) {
        std::cout << e.timestamp << " | " << e.type
                  << " | " << e.details << '\n';
        score += severity(e.type);
        if (e.type == "NETWORK_LOSS" || e.type == "CALL_DROPPED")
            ++networkEvents;
        if (e.type == "SIM_REPLACEMENT" || e.type == "PORT_OUT" ||
            e.type == "BANK_ALERT")
            ++highRiskEvents;
        if (e.type == "OPERATOR_CONFIRMATION" &&
            upper(e.details).find("FRAUD") != std::string::npos)
            operatorConfirmedFraud = true;
    }

    // Cap is only a display aid; this score is not a probability.
    score = std::min(score, 10);

    std::cout << "\n=== EVALUATION INDICATIVE ===\n";
    std::cout << "Indice d'attention: " << score << "/10\n";

    if (operatorConfirmedFraud) {
        std::cout << "ALERTE CRITIQUE: l'operateur a signale une fraude "
                     "dans les evenements saisis.\n";
    } else if (highRiskEvents > 0) {
        std::cout << "ALERTE: evenement sensible enregistre. Contacte "
                     "l'operateur via un canal officiel et demande une "
                     "verification ecrite.\n";
    } else if (networkEvents >= 2) {
        std::cout << "A VERIFIER: plusieurs incidents reseau/appels. "
                     "Ils ne prouvent pas un SIM swap; demande un diagnostic "
                     "a l'operateur.\n";
    } else {
        std::cout << "Aucun indicateur fort dans les evenements saisis. "
                     "Cela ne garantit pas l'absence de fraude.\n";
    }

    std::cout << "\nRappel: les coupures d'appels seules ne prouvent pas "
                 "un SIM swapping. Le programme ne contacte pas "
                 "l'operateur et ne surveille pas la SIM en temps reel.\n";
}

void exportReport(const std::vector<Event>& events, const std::string& path) {
    std::ofstream out(path);
    if (!out) {
        std::cerr << "Impossible de creer le rapport.\n";
        return;
    }
    out << "SIM SWAP MONITOR - RAPPORT LOCAL\n";
    out << "Evenements enregistres: " << events.size() << "\n\n";
    for (const auto& e : events)
        out << e.timestamp << " | " << e.type << " | " << e.details << '\n';
    out << "\nCe rapport est un journal de faits saisis manuellement, "
           "pas une preuve technique d'un SIM swap.\n";
    std::cout << "Rapport exporte dans " << path << '\n';
}

int main(int argc, char* argv[]) {
    const std::string dataFile = (argc > 1) ? argv[1] : "events.txt";

    while (true) {
        std::cout << "\n===== SIM SWAP MONITOR (C++17) =====\n"
                  << "Fichier local: " << dataFile << "\n"
                  << "1. Ajouter un evenement\n"
                  << "2. Analyser les evenements\n"
                  << "3. Exporter un rapport\n"
                  << "0. Quitter\n"
                  << "Choix: ";
        std::string choice;
        std::getline(std::cin, choice);

        if (choice == "0") break;
        if (choice == "1") {
            addEvent(dataFile);
        } else if (choice == "2" || choice == "3") {
            std::vector<Event> events;
            if (!loadEvents(dataFile, events)) {
                std::cerr << "Fichier introuvable. Ajoute d'abord un evenement.\n";
                continue;
            }
            if (choice == "2") analyze(events);
            else exportReport(events, "sim_swap_report.txt");
        } else {
            std::cout << "Choix invalide.\n";
        }
    }
    return 0;
}
