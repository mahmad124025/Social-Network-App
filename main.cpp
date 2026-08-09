// ============================================================
// main.cpp
// Entry point of the Social Network Application
// Only responsibility: create the app and call Run()
// All logic is delegated to SocialNetworkApp
// ============================================================

#include "SocialNetworkApp.h"

int main() {
    SocialNetworkApp app;
    app.loadData();
    app.Run();
    return 0;
}
