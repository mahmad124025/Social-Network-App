#pragma once
#include "strUtils.h"

// ============================================================
// Comment.h
// Represents a comment made by a User or Page on a Post
// Author can be a user ID (u...) or a page ID (p...)
// ============================================================

class Comment {
    char* commentId;  // unique comment ID e.g. "c1"
    char* authorId;   // user ID "u..." or page ID "p..."
    char* text;       // comment text

public:
    // Constructor: deep-copies all string parameters
    Comment(const char* cid, const char* aid, const char* txt) {
        commentId = strCopy(cid);
        authorId = strCopy(aid);
        text = strCopy(txt);
    }

    // Destructor: releases all heap memory
    ~Comment() {
        delete[] commentId;
        delete[] authorId;
        delete[] text;
    }

    // Getters
    const char* getId()       const { return commentId; }
    const char* getAuthorId() const { return authorId; }
    const char* getText()     const { return text; }
};

