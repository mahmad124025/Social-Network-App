#pragma once
#include <iostream>
#include <fstream>
#include "User.h"
#include "Page.h"
#include "Post.h"

// ============================================================
// SocialNetworkApp.h
// Master application class - owns all Users, Pages, and Posts
// Run() is the single entry point called from main()
// ============================================================

class SocialNetworkApp {
    // ---- Data Storage (double-pointer arrays) ----
    User** users;
    int     userCount, userCap;

    Page** pages;
    int     pageCount, pageCap;

    Post** posts;
    int     postCount, postCap;

    // ---- Application State ----
    User* currentUser;    // currently logged-in user (nullptr if none)
    Date    currentDate;    // system date set by user
    int     memoryCounter;  // counter for generating unique memory IDs

    // ---- Lookup Helpers ----
    User* findUser(const char* uid)  const;
    Page* findPage(const char* pid)  const;
    Post* findPost(const char* poid) const;

    // Returns the display name for any entity ID (user or page)
    const char* getEntityName(const char* id) const;

    // Grows the posts array when capacity is reached
    void growPosts();

    // Adds a post to the central posts array
    void addPostToArray(Post* p);

    // ---- Display Helpers ----
    void printSeparator() const;

    // Display a post in different contexts:
    //   context 0 = Home view      (no date shown)
    //   context 1 = Profile/Single (date on text line for activity)
    //   context 2 = Page view      (date on header line for activity)
    void displayPost(Post* p, int context, bool showComments) const;
    void displaySimplePost(Post* p, int context, bool showComments) const;
    void displayActivityPost(ActivityPost* p, int context, bool showComments) const;
    void displayMemoryPost(Memory* m) const;
    void displayComments(Post* p) const;

    // ---- Data Loading ----
    void loadUsers(const char* filename);
    void loadPages(const char* filename);
    void loadPosts(const char* filename);
    void loadComments(const char* filename);

    // ---- Command Handlers ----
    void cmdSetDate();
    void cmdSetCurrentUser();
    void cmdViewHome()        const;
    void cmdViewFriendList()  const;
    void cmdViewLikedPages()  const;
    void cmdLikePost();
    void cmdViewLikedList()   const;
    void cmdPostComment();
    void cmdViewPost()        const;
    void cmdSeeMemories()     const;
    void cmdShareMemory();
    void cmdViewProfile()     const;
    void cmdViewPage()        const;
    void cmdShowMenu()        const;

    // ---- Input Validation ----
    void clearInputBuffer() const;        // clears cin after bad input
    void readIdInput(char* dest) const;   // reads a single ID token safely
    void readLineInput(char* dest, int maxLen) const; // reads full line safely

public:
    SocialNetworkApp();
    ~SocialNetworkApp();

    // Loads all data from the four .txt files
    void loadData();

    // Main application loop - called from main()
    void Run();
};
