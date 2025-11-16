#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <sstream>

using namespace std;

static bool is_simple_note_token(const string &s) {
    if (s.empty()) return false;
    if (s.find('(') != string::npos || s.find(')') != string::npos || s.find('.') != string::npos)
        return false;
    size_t slash = s.find('/');
    if (slash == string::npos) return false;
    if (s.find('/', slash + 1) != string::npos) return false;
    string left = s.substr(0, slash);
    string right = s.substr(slash + 1);
    if (left.empty() || right.empty()) return false;
    for (char c : left)
        if (!(isdigit(static_cast<unsigned char>(c)) || c == '-')) return false;
    for (char c : right)
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}

static void parse_simple_note_token(const string &s, vector<string> &outFrets, int &outStringNum) {
    outFrets.clear();
    size_t slash = s.find('/');
    string left = s.substr(0, slash);
    string right = s.substr(slash + 1);
    size_t pos = 0;
    while (pos < left.size()) {
        size_t nxt = left.find('-', pos);
        if (nxt == string::npos) nxt = left.size();
        outFrets.push_back(left.substr(pos, nxt - pos));
        pos = nxt + 1;
    }
    outStringNum = stoi(right);
}

int main() {
    cout << "Paste VexTab text. Press Ctrl+D (Linux/macOS) or Ctrl+Z + Enter (Windows) when done:\n";

    string vextabSolo;
    string line;

    // read until EOF → fully automated, no END marker needed
    while (std::getline(cin, line)) {
        vextabSolo += line + "\n";
    }

    vector<string> parts;
    vector<bool> isToken;
    parts.reserve(vextabSolo.size() / 4 + 8);
    isToken.reserve(parts.capacity());

    string cur;
    bool curIsToken = false;
    for (size_t i = 0; i < vextabSolo.size(); ++i) {
        char c = vextabSolo[i];
        bool isTok = !isspace(static_cast<unsigned char>(c));
        if (cur.empty()) {
            cur.push_back(c);
            curIsToken = isTok;
        } else if (isTok == curIsToken) {
            cur.push_back(c);
        } else {
            parts.push_back(cur);
            isToken.push_back(curIsToken);
            cur.clear();
            cur.push_back(c);
            curIsToken = isTok;
        }
    }
    if (!cur.empty()) {
        parts.push_back(cur);
        isToken.push_back(curIsToken);
    }

    auto next_nonempty_token_index = [&](size_t idx)->int {
        for (size_t k = idx + 1; k < parts.size(); ++k) {
            if (isToken[k] && !parts[k].empty()) return (int)k;
        }
        return -1;
    };

    for (size_t i = 0; i < parts.size(); ++i) {
        if (!isToken[i]) continue;
        if (parts[i].empty()) continue;

        const string &token = parts[i];
        if (!is_simple_note_token(token)) continue;

        vector<string> collectedFrets;
        int stringNum = -1;
        parse_simple_note_token(token, collectedFrets, stringNum);

        vector<size_t> consumedTokenIndices;
        size_t curIdx = i;
        while (true) {
            int nxt = next_nonempty_token_index(curIdx);
            if (nxt == -1) break;
            if (parts[nxt] == "|") break;
            if (!parts[nxt].empty() && parts[nxt][0] == ':') break;
            if (!is_simple_note_token(parts[nxt])) break;

            vector<string> frets2;
            int string2 = -1;
            parse_simple_note_token(parts[nxt], frets2, string2);
            if (string2 != stringNum) break;

            for (auto &f : frets2) collectedFrets.push_back(f);
            consumedTokenIndices.push_back((size_t)nxt);
            curIdx = (size_t)nxt;
        }

        if (!consumedTokenIndices.empty()) {
            string compressed;
            for (size_t k = 0; k < collectedFrets.size(); ++k) {
                if (k) compressed.push_back('-');
                compressed += collectedFrets[k];
            }
            compressed.push_back('/');
            compressed += to_string(stringNum);

            parts[i] = compressed;

            for (size_t idx : consumedTokenIndices)
                parts[idx].clear();
        }
    }

    string result;
    result.reserve(vextabSolo.size() + 32);
    for (size_t i = 0; i < parts.size(); ++i)
        result += parts[i];

    cout << "\n--- Cleaned Output ---\n";
    cout << result;
    cout.flush();

    return 0;
}
