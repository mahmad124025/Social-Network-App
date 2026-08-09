#pragma once
// ============================================================
// strUtils.h
// Custom string helper functions (no <cstring> used)
// All operations done manually on raw char* arrays
// ============================================================

// Returns length of a null-terminated string
inline int strLen(const char* s) {
    int len = 0;
    while (s[len] != '\0') len++;
    return len;
}

// Returns a heap-allocated deep copy of s (caller must delete[])
inline char* strCopy(const char* s) {
    int len = strLen(s);
    char* copy = new char[len + 1];
    for (int i = 0; i <= len; i++)
        copy[i] = s[i];
    return copy;
}

// Returns true if s1 and s2 are exactly equal
inline bool strMatch(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) return false;
        i++;
    }
    return s1[i] == s2[i];
}

// Removes trailing whitespace/carriage-return from s in-place
inline void trimTrailing(char* s) {
    int len = strLen(s);
    while (len > 0 && (s[len - 1] == '\r' || s[len - 1] == '\n' ||
        s[len - 1] == ' ' || s[len - 1] == '\t'))
        s[--len] = '\0';
}

// Skips leading whitespace in s starting at index i, returns new index
inline int skipWS(const char* s, int i) {
    while (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')
        i++;
    return i;
}

// Reads one whitespace-delimited token from s at index i into dest
// Returns updated index after the token
inline int readToken(const char* s, int i, char* dest) {
    i = skipWS(s, i);
    int j = 0;
    while (s[i] != '\0' && s[i] != ' ' && s[i] != '\t' &&
        s[i] != '\r' && s[i] != '\n')
        dest[j++] = s[i++];
    dest[j] = '\0';
    return i;
}

// Reads an integer from s at index i into val
// Returns updated index after the integer
inline int readInt(const char* s, int i, int& val) {
    i = skipWS(s, i);
    val = 0;
    while (s[i] >= '0' && s[i] <= '9')
        val = val * 10 + (s[i++] - '0');
    return i;
}

// Reads rest of line from s at index i (trimmed) into dest
inline void readRest(const char* s, int i, char* dest) {
    i = skipWS(s, i);
    int j = 0;
    while (s[i] != '\0' && s[i] != '\r' && s[i] != '\n')
        dest[j++] = s[i++];
    while (j > 0 && (dest[j - 1] == ' ' || dest[j - 1] == '\t'))
        j--;
    dest[j] = '\0';
}

// Converts an integer to a string, stores result in dest
inline void intToStr(int n, char* dest) {
    if (n == 0) { dest[0] = '0'; dest[1] = '\0'; return; }
    char temp[20];
    int i = 0;
    while (n > 0) { temp[i++] = '0' + (n % 10); n /= 10; }
    int j = 0;
    while (i > 0) dest[j++] = temp[--i];
    dest[j] = '\0';
}

