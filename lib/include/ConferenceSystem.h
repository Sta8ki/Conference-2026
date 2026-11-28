#ifndef CONFERENCESYSTEM_H
#define CONFERENCESYSTEM_H

#include "Conference.h"
#include "Registration.h"

#include <memory>
#include <vector>

class ConferenceSystem {
public:
    ConferenceSystem();

    void add_conference(const std::shared_ptr<Conference>& conference);

    std::shared_ptr<Registration> register_participant(int conference_id,
                                                       const std::shared_ptr<Participant>& participant);
    bool cancel_registration(int registration_id, const std::string& reason);

    std::shared_ptr<Conference> find_conference(int id) const;
    std::shared_ptr<Registration> find_registration(int id) const;

    void print_conferences_sorted_by_fee() const;
    void print_registrations() const;
    void print_waiting_list(int conference_id) const;
    void print_statistics() const;

private:
    std::shared_ptr<Registration> create_registration(const std::shared_ptr<Conference>& conference,
                                                      const std::shared_ptr<Participant>& participant);

    std::vector<std::shared_ptr<Conference>> conferences;
    std::vector<std::shared_ptr<Registration>> registrations;
    int next_registration_id;
};

#endif
