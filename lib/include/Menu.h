#ifndef MENU_H
#define MENU_H

#include "ConferenceSystem.h"

#include <memory>
#include <string>

class Menu {
public:
    explicit Menu(ConferenceSystem& conference_system);

    void run();

private:
    void print_menu() const;
    void handle_choice(int choice);

    void register_participant();
    void pay_registration();
    void confirm_registration();
    void issue_badge();
    void mark_attendance();
    void issue_certificate();
    void cancel_registration();
    void show_registration();
    void show_waiting_list();

    std::string read_line(const std::string& prompt);
    int read_int(const std::string& prompt);
    double read_double(const std::string& prompt);
    std::shared_ptr<Registration> ask_registration();

    ConferenceSystem& system;
    bool input_ended;
};

#endif
