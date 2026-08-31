#pragma once

// One include per day. A solution file is just:
//
//     #include "aoc.h"
//
//     Answer part1(const Input& in) { ... }
//     Answer part2(const Input& in) { ... }
//
// main() lives at the bottom of this header. It locates the input, runs both
// parts and times them. The Makefile bakes an absolute root path in through
// -DAOC_ROOT, so the binary runs correctly from any working directory.

#include <bits/stdc++.h>
#include <openssl/evp.h>
using namespace std;

namespace aoc {

namespace detail {
// One digest context per thread, reused across calls. Allocating a fresh
// EVP_MD_CTX per hash dominates the runtime when a puzzle brute-forces
// millions of them.
struct Md5Ctx {
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    ~Md5Ctx() { EVP_MD_CTX_free(ctx); }
};
}  // namespace detail

// Raw 16-byte MD5 digest. Prefer this in a hot loop: checking for leading zero
// nibbles on the bytes is far cheaper than formatting hex and comparing strings.
inline array<unsigned char, 16> md5(string_view data) {
    static thread_local detail::Md5Ctx c;
    array<unsigned char, 16> digest{};
    unsigned int len = 0;
    EVP_DigestInit_ex(c.ctx, EVP_md5(), nullptr);
    EVP_DigestUpdate(c.ctx, data.data(), data.size());
    EVP_DigestFinal_ex(c.ctx, digest.data(), &len);
    return digest;
}

// Lowercase hex MD5, for when you actually need the string.
inline string md5_hex(string_view data) {
    static constexpr char hex[] = "0123456789abcdef";
    const auto digest = md5(data);
    string out(digest.size() * 2, '\0');
    for (size_t i = 0; i < digest.size(); i++) {
        out[2 * i] = hex[digest[i] >> 4];
        out[2 * i + 1] = hex[digest[i] & 0xf];
    }
    return out;
}

// A part returns whatever is natural for the puzzle -- an int, a long long, a
// string -- and Answer swallows it. Default-constructed it prints as a to-do,
// which is what the part2 stub returns while you are still on part 1.
struct Answer {
    string text = "(unimplemented)";

    Answer() = default;
    Answer(string s) : text(std::move(s)) {}
    Answer(const char* s) : text(s) {}

    template <class T>
        requires(!is_convertible_v<T, string> && !is_same_v<decay_t<T>, Answer>)
    Answer(const T& value) {
        ostringstream out;
        out << value;
        text = out.str();
    }
};

inline ostream& operator<<(ostream& os, const Answer& a) { return os << a.text; }

// The puzzle input. Views onto it are computed on first use and cached, so
// asking for lines() in both parts only pays for the parse once.
struct Input {
    string text;  // whole file, trailing newlines stripped

    mutable optional<vector<string>> lines_cache;
    mutable optional<vector<long long>> nums_cache;
    mutable optional<vector<vector<char>>> grid_cache;

    Input() = default;
    Input(string text) : text(std::move(text)) {}

    // Input split on newlines.
    const vector<string>& lines() const {
        if (!lines_cache) {
            vector<string> out;
            istringstream in(text);
            string line;
            while (getline(in, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                out.push_back(std::move(line));
            }
            lines_cache = std::move(out);
        }
        return *lines_cache;
    }

    // Every integer appearing anywhere in the input, in order, signs included.
    // Covers a surprising number of days where the surrounding words are noise.
    const vector<long long>& nums() const {
        if (!nums_cache) {
            vector<long long> out;
            for (size_t i = 0; i < text.size();) {
                bool negative = text[i] == '-' && i + 1 < text.size() && isdigit((unsigned char)text[i + 1]);
                if (negative || isdigit((unsigned char)text[i])) {
                    size_t start = i;
                    if (negative) i++;
                    while (i < text.size() && isdigit((unsigned char)text[i])) i++;
                    out.push_back(stoll(text.substr(start, i - start)));
                } else {
                    i++;
                }
            }
            nums_cache = std::move(out);
        }
        return *nums_cache;
    }

    // Input as a character grid, one row per line.
    const vector<vector<char>>& grid() const {
        if (!grid_cache) {
            vector<vector<char>> out;
            for (const string& line : lines()) out.emplace_back(line.begin(), line.end());
            grid_cache = std::move(out);
        }
        return *grid_cache;
    }

    // Whole input split on a delimiter, for the one-long-line days.
    vector<string> split(char delim) const {
        vector<string> out;
        istringstream in(text);
        string item;
        while (getline(in, item, delim)) out.push_back(item);
        return out;
    }
};

// Splits an arbitrary string, for chopping up a single line.
inline vector<string> split(const string& s, char delim) {
    vector<string> out;
    istringstream in(s);
    string item;
    while (getline(in, item, delim)) out.push_back(item);
    return out;
}

inline Input load(const string& path) {
    ifstream file(path);
    if (!file) {
        cerr << "aoc: could not open " << path << "\n";
        exit(1);
    }
    ostringstream buffer;
    buffer << file.rdbuf();
    string text = buffer.str();
    while (!text.empty() && (text.back() == '\n' || text.back() == '\r')) text.pop_back();

    Input input;
    input.text = std::move(text);
    return input;
}

}  // namespace aoc

using aoc::Answer;
using aoc::Input;
using aoc::md5;
using aoc::md5_hex;
using aoc::split;

// Absolute path to this directory, baked in by the Makefile.
#ifndef AOC_ROOT
#define AOC_ROOT "."
#endif

Answer part1(const Input& in);
Answer part2(const Input& in);

int main(int argc, char** argv) {
    // Which input to read comes from the binary's own name: build/07 reads
    // inputs/07.txt. Combined with the baked-in AOC_ROOT that makes the working
    // directory irrelevant, and it keeps the compile flags identical for every
    // day -- which is what lets them all share one precompiled header.
    string day = argc > 0 ? filesystem::path(argv[0]).stem().string() : "";
    if (day.ends_with("-dbg")) day.resize(day.size() - 4);

    const Input in = aoc::load(string(AOC_ROOT) + "/inputs/" + day + ".txt");

    auto run = [&](const char* label, Answer (*part)(const Input&)) {
        const auto start = chrono::steady_clock::now();
        const Answer answer = part(in);
        const double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
        cout << label << ": " << answer << "  (" << fixed << setprecision(2) << ms << " ms)\n";
    };

    run("Part 1", part1);
    run("Part 2", part2);
}
