#pragma once
#include "strUtils.h"

// ============================================================
// Page.h
// Represents a Facebook-like Page with an ID and name
// Posts belonging to pages are stored centrally in the App
// ============================================================

class Page {
    char* pageId;   // unique page ID e.g. "p1"
    char* name;     // page name e.g. "Food Fusion"

public:
    Page(const char* pid, const char* pname) {
        pageId = strCopy(pid);
        name = strCopy(pname);
    }

    ~Page() {
        delete[] pageId;
        delete[] name;
    }

    const char* getId()   const { return pageId; }
    const char* getName() const { return name; }
};

