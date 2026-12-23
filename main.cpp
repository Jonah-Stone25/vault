#include <iostream>
#include <string>
#include <cctype>
#include <random>
#include <algorithm>
#include <vector>

const std::size_t kMinLength = 8;
const std::size_t kGoodLength = 12;
const std::size_t kGreatLength = 16;
const std::size_t kMaxGenLength = 64;

const std::string kLower = "abcdefghijklmnopqrstuvwxyz";
const std::string kUpper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::string kDigits = "0123456789";
const std::string kSymbols = "!#$%&*+-=?@^_";

enum class Choice { Check, Generate, History, Quit, Invalid };
enum class Source { Checked, Generated };

struct HistoryEntry {
    std::string masked;
    int score = 0;
    std::string label;
    Source source = Source::Checked;
};

struct CharStats {
    std::size_t length = 0;
    int lower = 0;
    int upper = 0;
    int digits = 0;
    int symbols = 0;
};

bool is_common(const std::string& password);
CharStats analyze(const std::string& pw);
int score(const CharStats& s);
std::string label(const CharStats& s);

Choice parse_choice(const std::string& line);
bool parse_size(const std::string& text, std::size_t& out);
char pick(const std::string& pool, std::random_device& rng);
std::string generate(std::size_t length, bool use_symbols, std::random_device& rng);
std::string mask(const std::string& pw);
std::string to_string(Source s);
void print_report(const std::string& pw, std::vector<HistoryEntry>& history, Source source);
void check_password(const std::string& username);
void generate_password(std::random_device& rng, std::vector<HistoryEntry>& history);
void show_history(const std::vector<HistoryEntry>& history);

int main() {

    std::cout << "=== vault v0.3 ===" << '\n';

    std::string username;
    std::cout << "Username: ";
    if (!std::getline(std::cin, username)) {
        return 0;
    }

    bool running = true;
    while (running) {
        std::cout << '\n';
        std::cout << "1) Check a password\n";
        std::cout << "2) Generate a password\n";
        std::cout << "3) Show history\n";
        std::cout << "4) Quit\n";
        std::cout << "Choice: ";

        std::string line;
        if (!std::getline(std::cin, line)) {
            break;
        }

        switch (parse_choice(line)) {
            case Choice::Check:
                check_password(username);
                break;
            case Choice::Generate:
            case Choice::History:
                std::cout << "Coming soon.\n";
                break;
            case Choice::Quit:
                running = false;
                break;
            case Choice::Invalid:
                std::cout << "Unknown choice: " << line << '\n';
                break;            
        }
    }
    std::cout << "Bye." << '\n';
    return 0;
}


bool is_common(const std::string& password) {
    if (password == "123456" || password == "password") {
        return true;
    }
    return false;
}

CharStats analyze(const std::string& pw) {
    CharStats s;
    s.length = pw.size();

    for (std::size_t i = 0; i < pw.size(); ++i) {
        if (std::islower(static_cast<unsigned char>(pw[i]))) {
            ++s.lower;
        } else if (std::isupper(static_cast<unsigned char>(pw[i]))) {
            ++s.upper;
        } else if (std::isdigit(static_cast<unsigned char>(pw[i]))) {
            ++s.digits;
        } else if (!std::isalnum(static_cast<unsigned char>(pw[i]))) {
            ++s.symbols;
        }
    }
    return s;
}

int score(const CharStats& s) {
    int totalScore = 0;

    if (s.length >= kMinLength) {
        ++totalScore;
        if (s.length >= kGoodLength) {
            ++totalScore;
            if (s.length >= kGreatLength) {
                ++totalScore;
            }
        }
    }
    if (s.lower >= 1) 
        ++totalScore;
    if (s.upper >= 1)
        ++totalScore;
    if (s.digits >= 1)
        ++totalScore;
    if (s.symbols >= 1)
        ++totalScore;

    return totalScore;
 }

std::string label(const CharStats& s) {

    if (s.length < kMinLength)
        return "Very weak";
    
    int total = score(s);
    if (total <=2) {
        return "Very weak";
    } else if (total <= 4) {
        return "Weak";
    } else if (total <= 5) {
        return "Fair";
    } else if (total <= 6) {
        return "Strong";
    } else {
        return "Very strong";
    }
}

Choice parse_choice(const std::string& line) {
    if (line == "1") { 
        return Choice::Check;
    }
    if (line == "2") { 
        return Choice::Generate;
    }
    if (line == "3") { 
        return Choice::History;
    }
    if (line == "4") { 
        return Choice::Quit;
    }
    return Choice::Invalid;   // anything else
}

void check_password(const std::string& username) {
    std::cout << "Password: ";
    std::string password;
    if (!std::getline(std::cin, password) || password.empty()) {
        std::cout << "Nothing to check.\n";
        return;
    }

    if (is_common(password)) {
        std::cout << "Rejected: too common" << '\n';
    } else if (password == username) {
        std::cout << "Rejected: same as username\n";
    } else {
        const CharStats stats = analyze(password);
        
        std::cout << "Length: " << stats.length << ' ';
        std::cout << " lower: " << stats.lower << ' ';
        std::cout << " upper: " << stats.upper << ' ';
        std::cout << " digits: " << stats.digits << ' ';
        std::cout << " symbols: " << stats.symbols << '\n';
        std::cout << "Score: " << score(stats) << "/7 ";
        std::cout << "(" << label(stats) << ")" << '\n';
    }
}
