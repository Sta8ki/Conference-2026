#include "Registration.h"

#include <algorithm>
#include <iostream>
#include <vector>

Registration::Registration(int registration_id, const std::shared_ptr<Conference>& registered_conference,
                           const std::shared_ptr<Participant>& registered_participant)
    : id(registration_id), conference(registered_conference), participant(registered_participant),
      paid_amount(0.0), status(RegistrationStatus::REGISTERED) {
    fee_due = participant->calculate_fee(conference->get_base_fee());
    history.push(status);

    if (fee_due <= 0.0) {
        std::cout << "Participation is free: the payment stage is skipped." << std::endl;
        change_status(RegistrationStatus::PAID);
    }
}

bool Registration::fail(const std::string& message) const {
    std::cout << "Error: " << message << std::endl;
    return false;
}

void Registration::change_status(RegistrationStatus new_status) {
    status = new_status;
    history.push(new_status);
}

bool Registration::pay(double amount) {
    if (status != RegistrationStatus::REGISTERED) {
        return fail("payment is possible only at the REGISTERED stage.");
    }
    if (amount < fee_due) {
        return fail("insufficient amount: " + std::to_string(static_cast<int>(amount)) +
                    " USD paid, " + std::to_string(static_cast<int>(fee_due)) + " USD required.");
    }
    paid_amount = fee_due;
    change_status(RegistrationStatus::PAID);
    std::cout << "Payment of " << paid_amount << " USD accepted." << std::endl;
    if (amount > fee_due) {
        std::cout << "Change returned: " << amount - fee_due << " USD." << std::endl;
    }
    return true;
}

bool Registration::confirm() {
    if (status == RegistrationStatus::REGISTERED) {
        return fail("the registration cannot be confirmed before the payment.");
    }
    if (status != RegistrationStatus::PAID) {
        return fail("confirmation is possible only after the payment.");
    }
    change_status(RegistrationStatus::CONFIRMED);
    std::cout << "Registration #" << id << " is confirmed." << std::endl;
    return true;
}

bool Registration::issue_badge() {
    if (status != RegistrationStatus::CONFIRMED) {
        return fail("the badge can be issued only for a confirmed registration.");
    }
    badge_number = "BADGE-" + std::to_string(conference->get_id()) + "-" + std::to_string(id);
    change_status(RegistrationStatus::BADGE_ISSUED);
    std::cout << "Badge " << badge_number << " issued to " << participant->get_name() << "." << std::endl;
    return true;
}

bool Registration::mark_attended() {
    if (status != RegistrationStatus::BADGE_ISSUED) {
        return fail("attendance can be marked only after the badge is issued.");
    }
    change_status(RegistrationStatus::ATTENDED);
    std::cout << participant->get_name() << " is marked as present." << std::endl;
    return true;
}

bool Registration::issue_certificate() {
    if (status != RegistrationStatus::ATTENDED) {
        return fail("the certificate can be issued only after attendance is marked.");
    }
    change_status(RegistrationStatus::CERTIFIED);
    std::cout << participant->certificate_title() << " issued to "
              << participant->get_name() << "." << std::endl;
    return true;
}

// ---------- Branching ----------
bool Registration::cancel(const std::string& reason) {
    if (status == RegistrationStatus::CANCELLED) {
        return fail("the registration is already cancelled.");
    }
    if (status == RegistrationStatus::BADGE_ISSUED || status == RegistrationStatus::ATTENDED ||
        status == RegistrationStatus::CERTIFIED) {
        return fail("the registration cannot be cancelled after the badge is issued.");
    }

    double refund = paid_amount;
    paid_amount = 0.0;
    cancel_reason = reason;
    change_status(RegistrationStatus::CANCELLED);
    std::cout << "Registration #" << id << " was cancelled. Reason: " << reason << "." << std::endl;
    if (refund > 0.0) {
        std::cout << "Refund: " << refund << " USD." << std::endl;
    }
    return true;
}

void Registration::print_info() const {
    std::cout << "Registration #" << id << " | " << conference->get_title()
              << " | Status: " << status_to_string(status) << std::endl;
    std::cout << "  Participant: ";
    participant->print_info();
    std::cout << "  Fee: " << fee_due << " USD | Paid: " << paid_amount << " USD" << std::endl;
    if (!badge_number.empty()) {
        std::cout << "  Badge: " << badge_number << std::endl;
    }
    if (status == RegistrationStatus::CANCELLED) {
        std::cout << "  Cancel reason: " << cancel_reason << std::endl;
    }
}

void Registration::print_history() const {
    std::stack<RegistrationStatus> copy = history;
    std::vector<RegistrationStatus> items;
    while (!copy.empty()) {
        items.push_back(copy.top());
        copy.pop();
    }
    std::reverse(items.begin(), items.end());

    std::cout << "  History: ";
    for (std::size_t i = 0; i < items.size(); ++i) {
        std::cout << status_to_string(items[i]);
        if (i + 1 < items.size()) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
}

int Registration::get_id() const {
    return id;
}

int Registration::get_conference_id() const {
    return conference->get_id();
}

RegistrationStatus Registration::get_status() const {
    return status;
}

double Registration::get_fee_due() const {
    return fee_due;
}

double Registration::get_paid_amount() const {
    return paid_amount;
}

std::shared_ptr<Participant> Registration::get_participant() const {
    return participant;
}