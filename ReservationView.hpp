#ifndef RESERVATION_VIEW_HPP
#define RESERVATION_VIEW_HPP
#include "ReservationController.hpp"
#include <iostream>
#include <string>
#include <ctime>

using namespace std;

class ReservationView {
private:
    ReservationController& controller;

public:
    ReservationView(ReservationController& ctrl) : controller(ctrl) {}

    void displayAvailableSpots() const {
        ParkingSpot* available[50];
        int count = controller.getAvailableSpots(available, 50);

        cout << "Available Parking Spots : ";
        if (count == 0) {
            cout << "No available spots right now.\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            cout << "  " << available[i]->toString() << "\n";
        }
    }

    void handleCreateReservation(const string& userId, const string& vehiclePlate) {
        displayAvailableSpots();

        string spotId;
        int hoursFromNow = 0;
        int duration = 0;

        cout << "\nEnter Spot ID to reserve: ";
        getline(cin, spotId);
        cout << "Start after how many hours from now? ";
        cin >> hoursFromNow;
        cout << "Enter duration in hours: ";
        cin >> duration;
        cin.ignore();

        long long startTime = time(nullptr) + (hoursFromNow * 3600);

        try {
            Reservation* res = controller.createReservation(userId, vehiclePlate, spotId, startTime, duration);
            cout << "\n[SUCCESS] Reservation confirmed!\n"
                 << "  ID: " << res->getReservationId() << "\n"
                 << "  Spot: " << res->getSpotId() << "\n"
                 << "  Duration: " << res->getDurationHours() << " hour(s)\n";
        } catch (const exception& e) {
            cout << "\n[ERROR] Could not create reservation: " << e.what() << "\n";
        }
    }

    void handleCancelReservation() {
        string resId;
        cout << "\nEnter Reservation ID to cancel: ";
        getline(cin, resId);

        long long now = time(nullptr);
        cout << "\n" << controller.cancelReservation(resId, now) << "\n";
    }

    void showMenu(const string& userId, const string& vehiclePlate) {
        while (true) {
            cout << "Parking & Reservations Menu :"
                 << "1. View Available Parking Spots\n"
                 << "2. Create a Reservation\n"
                 << "3. Cancel a Reservation\n"
                 << "4. Back\n"
                 << "Choose an option: ";

            int choice = 0;
            cin >> choice;
            cin.ignore();

            if (choice == 1) displayAvailableSpots();
            else if (choice == 2) handleCreateReservation(userId, vehiclePlate);
            else if (choice == 3) handleCancelReservation();
            else if (choice == 4) break;
            else cout << "Invalid choice. Please try again.\n";
        }
    }
};

#endif
