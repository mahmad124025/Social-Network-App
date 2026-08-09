#pragma once
#include <iostream>
#include "Date.h"
#include "Comment.h"

// ============================================================
// Post.h
// Base class Post + derived classes ActivityPost and Memory
//
// Post type flags:
//   POST_SIMPLE   = 1  (plain shared post)
//   POST_ACTIVITY = 2  (post with an activity e.g. feeling/making)
//   POST_MEMORY   = 3  (shared memory pointing to an original post)
// ============================================================

#define POST_SIMPLE   1
#define POST_ACTIVITY 2
#define POST_MEMORY   3

#define MAX_LIKES    10
#define MAX_COMMENTS 10

// ============================================================
// Post - base class for all post types
// ============================================================
class Post {
protected:
    char* postId;        // unique post ID e.g. "post1"
    char* text;          // main description / text of the post
    Date      date;          // date the post was shared
    char* ownerId;       // user ID or page ID of the post owner
    int       postType;      // POST_SIMPLE, POST_ACTIVITY, or POST_MEMORY

    char** likedBy;       // dynamic array of entity IDs (max MAX_LIKES)
    int       likeCount;

    Comment** comments;      // dynamic array of Comment pointers (max MAX_COMMENTS)
    int       commentCount;

public:
    Post(const char* pid, const char* txt, const Date& d,
        const char* owner, int type)
        : date(d), postType(type), likeCount(0), commentCount(0)
    {
        postId = strCopy(pid);
        text = strCopy(txt);
        ownerId = strCopy(owner);

        // Allocate arrays at max capacity (spec says fixed max)
        likedBy = new char* [MAX_LIKES];
        comments = new Comment * [MAX_COMMENTS];

        for (int i = 0; i < MAX_LIKES; i++) likedBy[i] = nullptr;
        for (int i = 0; i < MAX_COMMENTS; i++) comments[i] = nullptr;
    }

    virtual ~Post() {
        delete[] postId;
        delete[] text;
        delete[] ownerId;

        for (int i = 0; i < likeCount; i++)    delete[] likedBy[i];
        delete[] likedBy;

        for (int i = 0; i < commentCount; i++) delete comments[i];
        delete[] comments;
    }

    // ---- Getters ----
    const char* getId()           const { return postId; }
    const char* getText()         const { return text; }
    const char* getOwnerId()      const { return ownerId; }
    Date        getDate()         const { return date; }
    int         getType()         const { return postType; }
    int         getLikeCount()    const { return likeCount; }
    int         getCommentCount() const { return commentCount; }

    const char* getLikedById(int i) const {
        if (i < 0 || i >= likeCount) return nullptr;
        return likedBy[i];
    }

    Comment* getComment(int i) const {
        if (i < 0 || i >= commentCount) return nullptr;
        return comments[i];
    }

    // ---- Checks ----
    bool isLikedBy(const char* entityId) const {
        for (int i = 0; i < likeCount; i++)
            if (strMatch(likedBy[i], entityId)) return true;
        return false;
    }

    // ---- Mutators ----

    // Adds a like from entityId; returns false if already liked or max reached
    bool addLike(const char* entityId) {
        if (likeCount >= MAX_LIKES) {
            std::cout << "Error: Maximum likes (" << MAX_LIKES << ") reached for this post.\n";
            return false;
        }
        if (isLikedBy(entityId)) {
            std::cout << "Error: This entity has already liked this post.\n";
            return false;
        }
        likedBy[likeCount++] = strCopy(entityId);
        return true;
    }

    // Adds a comment; returns false if max comments reached
    bool addComment(Comment* c) {
        if (commentCount >= MAX_COMMENTS) {
            std::cout << "Error: Maximum comments (" << MAX_COMMENTS << ") reached for this post.\n";
            return false;
        }
        comments[commentCount++] = c;
        return true;
    }
};

// ============================================================
// ActivityPost - post with an activity type and value
// e.g. "feeling excited", "making Kashmiri Chai", "Celebrating a birthday"
// ============================================================
class ActivityPost : public Post {
    int   activityType;   // 1=feeling, 2=thinking about, 3=making, 4=Celebrating
    char* activityValue;  // e.g. "excited", "Kashmiri Chai (Pink Tea)", "a birthday"

public:
    ActivityPost(const char* pid, const char* txt, const Date& d,
        const char* owner, int aType, const char* aValue)
        : Post(pid, txt, d, owner, POST_ACTIVITY), activityType(aType)
    {
        activityValue = strCopy(aValue);
    }

    ~ActivityPost() {
        delete[] activityValue;
    }

    int         getActivityType()  const { return activityType; }
    const char* getActivityValue() const { return activityValue; }

    // Returns the verb phrase for this activity type
    const char* getVerb() const {
        if (activityType == 1) return "feeling";
        if (activityType == 2) return "thinking about";
        if (activityType == 3) return "making";
        if (activityType == 4) return "Celebrating";
        return "";
    }
};

// ============================================================
// Memory - a post that re-shares an existing post
// originalPost is NOT owned by Memory (no delete in destructor)
// ============================================================
class Memory : public Post {
    Post* originalPost;  // pointer to the original post (not owned)

public:
    // memoryText is stored in Post::text
    Memory(const char* pid, const char* memoryText, const Date& d,
        const char* owner, Post* original)
        : Post(pid, memoryText, d, owner, POST_MEMORY),
        originalPost(original)
    {
    }

    // Do NOT delete originalPost here - it's owned by the app's posts array
    ~Memory() {}

    Post* getOriginalPost() const { return originalPost; }
};

