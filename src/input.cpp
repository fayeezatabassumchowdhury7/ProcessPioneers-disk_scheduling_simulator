#include "types.h"
#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <sstream>
using namespace std;

const int MAX_ARRIVAL = 1000000000;

string validateWorkload(const Workload& w)
{
    const Config& c = w.cfg;
    if (c.disk <= 0 || c.disk > 1000000) return "Disk size must be between 1 and 1000000.";
    if (c.head < 0 || c.head >= c.disk) return "Head position must be between 0 and disk size - 1.";
    if (c.dir != 1 && c.dir != -1) return "Direction must be R or L.";
    if (w.reqs.empty()) return "The request queue is empty.";
    if (w.reqs.size() > 100000) return "Too many requests (maximum is 100000).";
    for (const auto& r : w.reqs) {
        if (r.cylinder < 0 || r.cylinder >= c.disk)
            return "Request " + to_string(r.id) + ": cylinder " + to_string(r.cylinder) +
                   " is outside the disk range 0.." + to_string(c.disk - 1) + ".";
        if (r.arrival < 0)
            return "Request " + to_string(r.id) + ": arrival time cannot be negative.";
        if (r.arrival > MAX_ARRIVAL)
            return "Request " + to_string(r.id) + ": arrival time is too large (maximum " + to_string(MAX_ARRIVAL) + ").";
    }
    return "";
}

// Converts text to an int. Fails for empty text, letters after the number, or a value
// outside lo..hi (this includes numbers too big for an int).
static bool parseInt(const string& text, long lo, long hi, int& out)
{
    if (text.empty()) return false;
    char* end = nullptr;
    errno = 0;
    long x = strtol(text.c_str(), &end, 10);
    if (*end != '\0' || errno == ERANGE || x < lo || x > hi) return false;
    out = (int)x;
    return true;
}

// File format ('#' starts a comment line, blank lines are ignored):
//   disk head direction(R/L) countJump(1/0)
//   cylinder arrival          (one line per request; arrival is optional, default 0)
bool loadWorkload(const string& path, Workload& w, string& err)
{
    ifstream in(path);
    if (!in) { err = "Cannot open file: " + path; return false; }

    Workload tmp;
    tmp.cfg = {0, 0, 1, true};
    string line;
    int lineNo = 0;
    bool haveHeader = false;

    while (getline(in, line)) {
        lineNo++;
        size_t first = line.find_first_not_of(" \t\r");
        if (first == string::npos || line[first] == '#') continue;

        // split the line into words
        istringstream ss(line);
        vector<string> tok;
        string word;
        while (ss >> word) tok.push_back(word);
        string where = "Line " + to_string(lineNo) + ": ";

        if (!haveHeader) {
            if (tok.size() != 4 || !parseInt(tok[0], -2000000000L, 2000000000L, tmp.cfg.disk) ||
                !parseInt(tok[1], -2000000000L, 2000000000L, tmp.cfg.head)) {
                err = where + "header must be: disk head R|L 1|0";
                return false;
            }
            const string& d = tok[2];
            if (d == "R" || d == "r") tmp.cfg.dir = 1;
            else if (d == "L" || d == "l") tmp.cfg.dir = -1;
            else { err = where + "direction must be R or L"; return false; }
            if (tok[3] != "0" && tok[3] != "1") {
                err = where + "return-jump flag must be 0 or 1";
                return false;
            }
            tmp.cfg.countJump = (tok[3] == "1");
            haveHeader = true;
        } else {
            int cyl = 0, arr = 0;
            if (tok.size() > 2) { err = where + "too many values"; return false; }
            if (!parseInt(tok[0], -2000000000L, 2000000000L, cyl)) {
                err = where + "expected 'cylinder [arrival]'";
                return false;
            }
            if (tok.size() == 2 && !parseInt(tok[1], -(long)MAX_ARRIVAL, MAX_ARRIVAL, arr)) {
                err = where + "arrival must be a whole number up to " + to_string(MAX_ARRIVAL);
                return false;
            }
            tmp.reqs.push_back({(int)tmp.reqs.size() + 1, cyl, arr});
        }
    }
    if (!haveHeader) { err = "File is empty (no header line)."; return false; }

    err = validateWorkload(tmp);
    if (!err.empty()) return false;
    w = tmp;
    return true;
}

bool saveWorkload(const string& path, const Workload& w, string& err)
{
    ofstream out(path);
    if (!out) { err = "Cannot write file: " + path; return false; }
    out << "# disk head direction countJump\n";
    out << w.cfg.disk << " " << w.cfg.head << " " << (w.cfg.dir > 0 ? 'R' : 'L') << " "
        << (w.cfg.countJump ? 1 : 0) << "\n";
    out << "# cylinder arrival\n";
    for (const auto& r : w.reqs) out << r.cylinder << " " << r.arrival << "\n";
    return true;
}
