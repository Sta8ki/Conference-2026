#include "Conference.h"
#include "ConferenceSystem.h"
#include "Menu.h"

#include <memory>

int main() {
    ConferenceSystem system;

    system.add_conference(std::make_shared<Conference>(1, "Modern C++ Days", "2026-12-05", 3, 50.0));
    system.add_conference(std::make_shared<Conference>(2, "AI in Education", "2026-12-12", 100, 80.0));
    system.add_conference(std::make_shared<Conference>(3, "Open Source Meetup", "2026-12-20", 5, 0.0));

    Menu menu(system);
    menu.run();

    return 0;
}