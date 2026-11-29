#include "Menu.h"

#include "SpeakerParticipant.h"
#include "StudentParticipant.h"

#include <iostream>

Menu::Menu(ConferenceSystem& conference_system)
    : system(conference_system), input_ended(false) {}

std::string Menu::read_line(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        input_ended = true;
        return "";
    }
    return line;
}

int Menu::read_int(const std::string& prompt) {
    std::string line = read_line(prompt);
    try {
        return std::stoi(line);
    } catch (...) {
        return -1;
    }
}

double Menu::read_double(const std::string& prompt) {
    std::string line = read_line(prompt);
    try {
        return std::stod(line);
    } catch (...) {
        return -1.0;
    }
}

std::shared_ptr<Registration> Menu::ask_registration() {
    system.print_registrations();
    int id = read_int("Registration id: ");
    std::shared_ptr<Registration> registration = system.find_registration(id);
    if (!registration) {
        std::cout << "Error: registration was not found." << std::endl;
    }
    return registration;
}

void Menu::print_menu() const {
    std::cout << std::endl;
    std::cout << "===== CONFERENCE REGISTRATION SYSTEM =====" << std::endl;
    std::cout << " 1. Show conferences" << std::endl;
    std::cout << " 2. Register participant" << std::endl;
    std::cout << " 3. Pay for registration" << std::endl;
    std::cout << " 4. Confirm registration" << std::endl;
    std::cout << " 5. Issue badge" << std::endl;
    std::cout << " 6. Mark attendance" << std::endl;
    std::cout << " 7. Issue certificate" << std::endl;
    std::cout << " 8. Cancel registration" << std::endl;
    std::cout << " 9. Show registration info and history" << std::endl;
    std::cout << "10. Show waiting list" << std::endl;
    std::cout << "11. Statistics" << std::endl;
    std::cout << " 0. Exit" << std::endl;
}

void Menu::run() {
    int choice = -1;
    do {
        print_menu();
        choice = read_int("Your choice: ");
        if (input_ended) {
            break;
        }
        handle_choice(choice);
    } while (choice != 0);
    std::cout << "Goodbye!" << std::endl;
}

void Menu::handle_choice(int choice) {
    switch (choice) {
        case 1:  system.print_conferences_sorted_by_fee(); break;
        case 2:  register_participant(); break;
        case 3:  pay_registration(); break;
        case 4:  confirm_registration(); break;
        case 5:  issue_badge(); break;
        case 6:  mark_attendance(); break;
        case 7:  issue_certificate(); break;
        case 8:  cancel_registration(); break;
        case 9:  show_registration(); break;
        case 10: show_waiting_list(); break;
        case 11: system.print_statistics(); break;
        case 0:  break;
        default: std::cout << "Unknown option, try again." << std::endl;
    }
}

void Menu::register_participant() {
    system.print_conferences_sorted_by_fee();
    int conference_id = read_int("Conference id: ");
    int type = read_int("Participant type (1 - regular, 2 - student, 3 - speaker): ");
    std::string name = read_line("Name: ");
    std::string email = read_line("Email: ");

    std::shared_ptr<Participant> participant;
    if (type == 2) {
        participant = std::make_shared<StudentParticipant>(name, email, read_line("University: "));
    } else if (type == 3) {
        participant = std::make_shared<SpeakerParticipant>(name, email, read_line("Talk topic: "));
    } else if (type == 1) {
        participant = std::make_shared<Participant>(name, email);
    } else {
        std::cout << "Error: unknown participant type." << std::endl;
        return;
    }
    system.register_participant(conference_id, participant);
}

void Menu::pay_registration() {
    std::shared_ptr<Registration> registration = ask_registration();
    if (!registration) {
        return;
    }
    std::cout << "Fee to pay: " << registration->get_fee_due() << " USD" << std::endl;
    registration->pay(read_double("Amount: "));
}

void Menu::confirm_registration() {
    std::shared_ptr<Registration> registration = ask_registration();
    if (registration) {
        registration->confirm();
    }
}

void Menu::issue_badge() {
    std::shared_ptr<Registration> registration = ask_registration();
    if (registration) {
        registration->issue_badge();
    }
}

void Menu::mark_attendance() {
    std::shared_ptr<Registration> registration = ask_registration();
    if (registration) {
        registration->mark_attended();
    }
}

void Menu::issue_certificate() {
    std::shared_ptr<Registration> registration = ask_registration();
    if (registration) {
        registration->issue_certificate();
    }
}

void Menu::cancel_registration() {
    std::shared_ptr<Registration> registration = ask_registration();
    if (!registration) {
        return;
    }
    system.cancel_registration(registration->get_id(), read_line("Reason: "));
}

void Menu::show_registration() {
    std::shared_ptr<Registration> registration = ask_registration();
    if (registration) {
        registration->print_info();
        registration->print_history();
    }
}

void Menu::show_waiting_list() {
    system.print_conferences_sorted_by_fee();
    system.print_waiting_list(read_int("Conference id: "));
}
