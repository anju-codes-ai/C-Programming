
#include <stdio.h>
#include <string.h>

#define TOTAL_SEATS 40

struct Booking {
    int ticketID;
    char passengerName[50];
    int age;
    int seatNumber;
    char destination[50];
};

int getNextTicketID() {
    FILE *fp;
    struct Booking b;
    int id = 1001;

    fp = fopen("bus_bookings.dat", "rb");

    if (fp == NULL)
        return id;

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        if (b.ticketID >= id)
            id = b.ticketID + 1;
    }

    fclose(fp);
    return id;
}

int isSeatBooked(int seat) {
    FILE *fp;
    struct Booking b;

    fp = fopen("bus_bookings.dat", "rb");

    if (fp == NULL)
        return 0;

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        if (b.seatNumber == seat) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void bookTicket() {
    FILE *fp;
    struct Booking b;

    printf("\nEnter Passenger Name: ");
    scanf(" %49[^\n]", b.passengerName);

    printf("Enter Passenger Age: ");

    if (scanf("%d", &b.age) != 1 || b.age <= 0) {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter Destination: ");
    scanf(" %49[^\n]", b.destination);

    printf("\nAvailable Seats:\n");

    for (int i = 1; i <= TOTAL_SEATS; i++) {
        if (!isSeatBooked(i))
            printf("%d ", i);
    }

    printf("\n\nChoose Seat Number (1-%d): ", TOTAL_SEATS);

    if (scanf("%d", &b.seatNumber) != 1 ||
        b.seatNumber < 1 || b.seatNumber > TOTAL_SEATS) {
        printf("Invalid seat number!\n");
        return;
    }

    if (isSeatBooked(b.seatNumber)) {
        printf("Sorry! This seat is already booked.\n");
        return;
    }

    b.ticketID = getNextTicketID();

    fp = fopen("bus_bookings.dat", "ab");

    if (fp == NULL) {
        printf("Unable to open booking file!\n");
        return;
    }

    if (fwrite(&b, sizeof(b), 1, fp) != 1) {
        printf("Error saving booking!\n");
        fclose(fp);
        return;
    }

    fclose(fp);

    printf("\nTicket Booked Successfully!\n");
    printf("Ticket ID: %d\n", b.ticketID);
    printf("Passenger: %s\n", b.passengerName);
    printf("Seat Number: %d\n", b.seatNumber);
    printf("Destination: %s\n", b.destination);
}

void displayBookings() {
    FILE *fp;
    struct Booking b;
    int found = 0;

    fp = fopen("bus_bookings.dat", "rb");

    if (fp == NULL) {
        printf("\nNo bookings found!\n");
        return;
    }

    printf("\n========== BUS BOOKINGS ==========\n");

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        printf("\nTicket ID: %d\n", b.ticketID);
        printf("Passenger: %s\n", b.passengerName);
        printf("Age: %d\n", b.age);
        printf("Seat Number: %d\n", b.seatNumber);
        printf("Destination: %s\n", b.destination);
        found = 1;
    }

    if (!found)
        printf("No bookings available!\n");

    fclose(fp);
}

void searchBooking() {
    FILE *fp;
    struct Booking b;
    int id, found = 0;

    printf("\nEnter Ticket ID: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ticket ID!\n");
        return;
    }

    fp = fopen("bus_bookings.dat", "rb");

    if (fp == NULL) {
        printf("No booking records found!\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        if (b.ticketID == id) {
            printf("\nBooking Found!\n");
            printf("Passenger: %s\n", b.passengerName);
            printf("Age: %d\n", b.age);
            printf("Seat: %d\n", b.seatNumber);
            printf("Destination: %s\n", b.destination);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Booking not found!\n");

    fclose(fp);
}

void cancelBooking() {
    FILE *fp, *temp;
    struct Booking b;
    int id, found = 0;

    printf("\nEnter Ticket ID to Cancel: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ticket ID!\n");
        return;
    }

    fp = fopen("bus_bookings.dat", "rb");

    if (fp == NULL) {
        printf("No booking records found!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if (temp == NULL) {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        if (b.ticketID == id) {
            found = 1;
        } else {
            if (fwrite(&b, sizeof(b), 1, temp) != 1) {
                printf("Error writing temporary file!\n");
                fclose(fp);
                fclose(temp);
                remove("temp.dat");
                return;
            }
        }
    }

    fclose(fp);
    fclose(temp);

    if (!found) {
        remove("temp.dat");
        printf("Booking not found!\n");
        return;
    }

    if (remove("bus_bookings.dat") != 0) {
        printf("Could not replace booking file!\n");
        remove("temp.dat");
        return;
    }

    if (rename("temp.dat", "bus_bookings.dat") != 0) {
        printf("Booking file replacement failed!\n");
        return;
    }

    printf("Ticket Cancelled Successfully!\n");
}

void availableSeats() {
    int count = 0;

    printf("\nAvailable Seat Numbers:\n");

    for (int i = 1; i <= TOTAL_SEATS; i++) {
        if (!isSeatBooked(i)) {
            printf("%d ", i);
            count++;
        }
    }

    printf("\nTotal Available Seats: %d\n", count);
}

int main() {
    int choice;

    do {
        printf("\n===== BUS RESERVATION SYSTEM =====\n");
        printf("1. Book Ticket\n");
        printf("2. Display All Bookings\n");
        printf("3. Search Booking\n");
        printf("4. Cancel Booking\n");
        printf("5. Check Available Seats\n");
        printf("6. Exit\n");
        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {
            case 1:
                bookTicket();
                break;

            case 2:
                displayBookings();
                break;

            case 3:
                searchBooking();
                break;

            case 4:
                cancelBooking();
                break;

            case 5:
                availableSeats();
                break;

            case 6:
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}
