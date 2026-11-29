#pragma once
#include <algorithm>
#include <chrono>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

namespace ui
{

inline constexpr const char* RST = "\x1b[0m";
inline constexpr const char* BOLD = "\x1b[1m";
inline constexpr const char* DIM = "\x1b[90m";
inline constexpr const char* RED = "\x1b[91m";
inline constexpr const char* GRN = "\x1b[92m";
inline constexpr const char* YEL = "\x1b[93m";
inline constexpr const char* BLU = "\x1b[94m";
inline constexpr const char* MAG = "\x1b[95m";
inline constexpr const char* CYN = "\x1b[96m";


inline const char* bg(int c)
{
    switch (c)
    {
    case 1:
        return "\x1b[30;103m";
    case 2:
        return "\x1b[30;102m";
    case 3:
        return "\x1b[97;41m";
    case 4:
        return "\x1b[97;44m";
    case 5:
        return "\x1b[97;45m";
    case 6:
        return "\x1b[30;106m";
    default:
        return "\x1b[1;92m";
    }
}
inline const char* nodeStyle(int c)
{
    return c == 0 ? "\x1b[30;47m" : bg(c);
}
inline const char* fgOf(int c)
{
    switch (c)
    {
    case 1:
        return YEL;
    case 2:
        return GRN;
    case 3:
        return RED;
    case 4:
        return BLU;
    case 5:
        return MAG;
    case 6:
        return CYN;
    default:
        return "\x1b[96m";
    }
}

inline void init()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD m = 0;
    if (GetConsoleMode(h, &m)) SetConsoleMode(h, m | 0x0004);  // ENABLE_VIRTUAL_TERMINAL_PROCESSING
#endif
}

inline void sleepMs(int ms)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}
inline double nowMs()
{
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}
inline std::mt19937& rng()
{
    static std::mt19937 g{std::random_device{}()};
    return g;
}
inline int randInt(int lo, int hi)
{
    return std::uniform_int_distribution<int>(lo, hi)(rng());
}


inline void info(const std::string& s)
{
    std::cout << CYN << "  " << s << RST << "\n";
}
inline void good(const std::string& s)
{
    std::cout << GRN << "  " << s << RST << "\n";
}
inline void warn(const std::string& s)
{
    std::cout << YEL << "  " << s << RST << "\n";
}
inline void bad(const std::string& s)
{
    std::cout << RED << "  " << s << RST << "\n";
}
inline void note(const std::string& s)
{
    std::cout << DIM << "  " << s << RST << "\n";
}

inline std::string rep(const char* s, int n)
{
    std::string r;
    for (int i = 0; i < n; ++i) r += s;
    return r;
}
inline std::string ctr(const std::string& s, int w)
{
    int l = (int)s.size();
    if (l >= w) return s;
    int left = (w - l) / 2;
    return std::string(left, ' ') + s + std::string(w - l - left, ' ');
}
inline int len(int v)
{
    return (int)std::to_string(v).size();
}

inline void title(const std::string& t)
{
    int w = (int)t.size() + 4;
    std::cout << "\n" << BOLD << CYN << "╔" << rep("═", w) << "╗\n"
              << "║  " << t << "  ║\n"
              << "╚" << rep("═", w) << "╝" << RST << "\n";
}


inline std::string readLine()
{
    std::string s;
    if (!std::getline(std::cin, s))
    {
        std::cout << "\n";
        std::exit(0);
    }
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ')) s.pop_back();
    return s;
}
inline long long askInt(const std::string& p, long long lo, long long hi, long long def = LLONG_MIN)
{
    for (;;)
    {
        std::cout << YEL << "  " << p << RST << DIM << " [" << lo << "-" << hi << "]";
        if (def != LLONG_MIN) std::cout << " (Enter=" << def << ")";
        std::cout << RST << ": ";
        std::string s = readLine();
        if (s.empty() && def != LLONG_MIN) return def;
        char* e = nullptr;
        long long v = std::strtoll(s.c_str(), &e, 10);
        if (s.empty() || *e != '\0')
        {
            bad("Please type a whole number.");
            continue;
        }
        if (v < lo || v > hi)
        {
            bad("Out of range.");
            continue;
        }
        return v;
    }
}
inline bool askYes(const std::string& p, bool def = true)
{
    std::cout << YEL << "  " << p << RST << DIM << (def ? " [Y/n]" : " [y/N]") << RST << ": ";
    std::string s = readLine();
    if (s.empty()) return def;
    return s[0] == 'y' || s[0] == 'Y';
}

inline std::vector<int> askList(const std::string& p, int lo, int hi, size_t maxCount = 100000)
{
    for (;;)
    {
        std::cout << YEL << "  " << p << RST << DIM << " (e.g. 5 3 8, range " << lo << ".." << hi << ")" << RST << ": ";
        std::string s = readLine();
        for (char& c : s) if (c == ',') c = ' ';
        std::vector<int> r;
        bool ok = true;
        size_t i = 0;
        while (i < s.size())
        {
            while (i < s.size() && s[i] == ' ') ++i;
            if (i >= s.size()) break;
            char* e = nullptr;
            long long v = std::strtoll(s.c_str() + i, &e, 10);
            if (e == s.c_str() + i)
            {
                ok = false;
                break;
            }
            if (v < lo || v > hi)
            {
                ok = false;
                break;
            }
            r.push_back((int)v);
            i = (size_t)(e - s.c_str());
        }
        if (!ok || r.empty())
        {
            bad("Invalid list. Use only numbers in the allowed range.");
            continue;
        }
        if (r.size() > maxCount)
        {
            bad("Too many numbers.");
            continue;
        }
        return r;
    }
}
inline void pause()
{
    std::cout << DIM << "\n  Press Enter to continue..." << RST;
    readLine();
}

inline int menu(const std::vector<std::string>& items, const std::string& head = "Choose")
{
    std::cout << "\n";
    for (size_t i = 0; i < items.size(); ++i)
        std::cout << "  " << BOLD << YEL << i << RST << ". " << items[i] << "\n";
    return (int)askInt(head, 0, (long long)items.size() - 1);
}

inline void drawCells(const std::vector<int>& v, const std::vector<int>& col, int emptySlots = 0,
                      const std::vector<std::string>& labels = {})
{
    int w = 2;
    for (int x : v) w = std::max(w, len(x) + 2);
    int total = (int)v.size() + emptySlots;
    int per = std::max(1, 104 / (w + 1));
    for (int s = 0; s < total; s += per)
    {
        int e = std::min(total, s + per);
        std::cout << "  " << GRN << "┌";
        for (int k = s; k < e; ++k) std::cout << rep("─", w) << (k < e - 1 ? "┬" : "┐");
        std::cout << RST << "\n  ";
        for (int k = s; k < e; ++k)
        {
            std::cout << GRN << "│" << RST;
            if (k < (int)v.size())
            {
                int c = k < (int)col.size() ? col[k] : 0;
                std::cout << bg(c) << ctr(std::to_string(v[k]), w) << RST;
            }
            else std::cout << DIM << ctr("·", w) << RST;
        }
        std::cout << GRN << "│" << RST << "\n  " << GRN << "└";
        for (int k = s; k < e; ++k) std::cout << rep("─", w) << (k < e - 1 ? "┴" : "┘");
        std::cout << RST << "\n  ";
        for (int k = s; k < e; ++k) std::cout << DIM << ctr(std::to_string(k), w + 1) << RST;
        std::cout << "\n";
        if (!labels.empty())
        {
            std::cout << "  ";
            for (int k = s; k < e; ++k)
                std::cout << CYN << ctr(k < (int)labels.size() ? labels[k] : "", w + 1) << RST;
            std::cout << "\n";
        }
    }
}

}
