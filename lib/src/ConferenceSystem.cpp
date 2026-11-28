#include "ConferenceSystem.h"

#include <algorithm>
#include <iostream>
#include <numeric>

ConferenceSystem::ConferenceSystem() : next_registration_id(1) {}

void ConferenceSystem::add_conference(const std::shared_ptr<Conference>& conference) {
    conferences.push_back(conference);
}

std::shared_ptr<Registration> ConferenceSystem::create_registration(
        const std::shared_ptr<Conference>& conference,
        const std::shared_ptr<Participant>& participant) {
    auto registration = std::make_shared<Registration>(next_registration_id++, conference, participant);
    conference->take_seat();
    registrations.push_back(registration);
    std::cout << participant->get_name() << " is registered for \"" << conference->get_title()
              << "\" (registration #" << registration->get_id() << ")." << std::endl;
    return registration;
}

std::shared_ptr<Registration> ConferenceSystem::register_participant(
        int conference_id, const std::shared_ptr<Participant>& participant) {
    std::shared_ptr<Conference> conference = find_conference(conference_id);
    if (!conference) {
        std::cout << "Error: conference #" << conference_id << " was not found." << std::endl;
        return nullptr;
    }

    bool already_registered = std::any_of(registrations.begin(), registrations.end(),
        [&](const std::shared_ptr<Registration>& r) {
            return r->get_conference_id() == conference_id &&
                   r->get_status() != RegistrationStatus::CANCELLED &&
                   r->get_participant()->get_email() == participant->get_email();
        });
    if (already_registered) {
        std::cout << "Error: " << participant->get_email()
                  << " is already registered for this conference." << std::endl;
        return nullptr;
    }

    if (!conference->has_free_seat()) {
        conference->add_to_waiting(participant);
        std::cout << "No free seats (" << conference->get_capacity() << "). "
                  << participant->get_name() << " was added to the waiting list." << std::endl;
        return nullptr;
    }

    return create_registration(conference, participant);
}

bool ConferenceSystem::cancel_registration(int registration_id, const std::string& reason) {
    std::shared_ptr<Registration> registration = find_registration(registration_id);
    if (!registration) {
        std::cout << "Error: registration #" << registration_id << " was not found." << std::endl;
        return false;
    }
    if (!registration->cancel(reason)) {
        return false;
    }

    std::shared_ptr<Conference> conference = find_conference(registration->get_conference_id());
    conference->release_seat();
    
    std::shared_ptr<Participant> next = conference->pop_waiting();
    if (next) {
        std::cout << next->get_name() << " moved from the waiting list." << std::endl;
        create_registration(conference, next);
    }
    return true;
}

std::shared_ptr<Conference> ConferenceSystem::find_conference(int id) const {
    auto it = std::find_if(conferences.begin(), conferences.end(),
        [id](const std::shared_ptr<Conference>& c) { return c->get_id() == id; });
    return it != conferences.end() ? *it : nullptr;
}

std::shared_ptr<Registration> ConferenceSystem::find_registration(int id) const {
    auto it = std::find_if(registrations.begin(), registrations.end(),
        [id](const std::shared_ptr<Registration>& r) { return r->get_id() == id; });
    return it != registrations.end() ? *it : nullptr;
}

void ConferenceSystem::print_conferences_sorted_by_fee() const {
    std::vector<std::shared_ptr<Conference>> sorted = conferences;
    std::sort(sorted.begin(), sorted.end(),
        [](const std::shared_ptr<Conference>& a, const std::shared_ptr<Conference>& b) {
            return a->get_base_fee() < b->get_base_fee();
        });

    std::cout << "--- Conferences (sorted by fee) ---" << std::endl;
    for (const auto& conference : sorted) {
        conference->print_info();
    }
}

void ConferenceSystem::print_registrations() const {
    std::cout << "--- Registrations ---" << std::endl;
    if (registrations.empty()) {
        std::cout << "No registrations yet." << std::endl;
    }
    for (const auto& registration : registrations) {
        std::cout << "#" << registration->get_id() << " | "
                  << registration->get_participant()->get_name() << " | "
                  << status_to_string(registration->get_status()) << std::endl;
    }
}

void ConferenceSystem::print_waiting_list(int conference_id) const {
    std::shared_ptr<Conference> conference = find_conference(conference_id);
    if (!conference) {
        std::cout << "Error: conference #" << conference_id << " was not found." << std::endl;
        return;
    }
    conference->print_waiting_list();
}

void ConferenceSystem::print_statistics() const {
    auto count_status = [this](RegistrationStatus status) {
        return std::count_if(registrations.begin(), registrations.end(),
            [status](const std::shared_ptr<Registration>& r) { return r->get_status() == status; });
    };

    double revenue = std::accumulate(registrations.begin(), registrations.end(), 0.0,
        [](double sum, const std::shared_ptr<Registration>& r) { return sum + r->get_paid_amount(); });

    std::cout << "--- Statistics ---" << std::endl;
    std::cout << "Total registrations: " << registrations.size() << std::endl;
    std::cout << "Registered: " << count_status(RegistrationStatus::REGISTERED)
              << " | Paid: " << count_status(RegistrationStatus::PAID)
              << " | Confirmed: " << count_status(RegistrationStatus::CONFIRMED)
              << " | Badge issued: " << count_status(RegistrationStatus::BADGE_ISSUED) << std::endl;
    std::cout << "Attended: " << count_status(RegistrationStatus::ATTENDED)
              << " | Certified: " << count_status(RegistrationStatus::CERTIFIED)
              << " | Cancelled: " << count_status(RegistrationStatus::CANCELLED) << std::endl;
    std::cout << "Total income: " << revenue << " USD" << std::endl;
}
