
#include <iostream>
#include <iomanip>
using namespace std;

// a. getPrice
double getPrice(int roomType) {
    if (roomType == 1) return 150.00;
    else if (roomType == 2) return 200.00;
    else if (roomType == 3) return 300.00;
    else return 0.0; // invalid
}

// b. calculateDiscount
double calculateDiscount(double subtotal, int nights) {
    double rate;

    if (nights >= 1 && nights <= 2)
        rate = 0.00;
    else if (nights >= 3 && nights <= 5)w
        rate = 0.05;
    else
        rate = 0.10;

    return subtotal * rate;
}

// c. computeAmounts
void computeAmounts(double price, int nights, double& subtotal, double& discount, double& afterDiscount) {
    subtotal = price * nights;
    discount = calculateDiscount(subtotal, nights);
    afterDiscount = subtotal - discount;
}

// d. applyPromo
double applyPromo(double afterDiscount) {
    char promo;
    cout << "Do you have a promo code? (Y/N): ";
    cin >> promo;

    if (promo == 'Y' || promo == 'y') {
        double promoDisc = afterDiscount * 0.10;
        cout << "Promo discount (10%): RM " << fixed << setprecision(2) << promoDisc << endl;
        return promoDisc;
    }
    return 0.0; // no promo discount
}

// e. displayMessage
void displayMessage(double finalTotal) {
    if (finalTotal > 1200)
        cout << "VIP CUSTOMER: Free airport pickup included!\n";
    else if (finalTotal < 300)
        cout << "Enjoy your vacation!\n";
    else
        cout << "Thank you for booking with FTMK GRAND HOTEL.\n";
}

// f. displaySummary
void displaySummary(double price, int nights, double subtotal, double discount, double promoDiscount, double finalTotal) {
    cout << "\n------------ BOOKING SUMMARY ------------\n";
    cout << fixed << setprecision(2);
    cout << "Price per night : RM " << price << endl;
    cout << "Nights Stayed   : " << nights << endl;
    cout << "Subtotal        : RM " << subtotal << endl;
    cout << "Discount        : RM " << discount << endl;
    cout << "Promo Discount  : RM " << promoDiscount << endl;
    cout << "-----------------------------------------\n";
    cout << "Final Total     : RM " << finalTotal << endl;
    cout << "-----------------------------------------\n";
}

// g. updateOverallTotal (pass-by-reference)
void updateOverallTotal(double finalTotal, double& overallTotal) {
    overallTotal += finalTotal;
}

int main() {

    int roomType, nights;
    char repeat;
    double overallTotal = 0.0;   // keeps track of all bookings

    do {
        cout << "=========================================\n";
        cout << "       FTMK GRAND HOTEL BOOKING\n";
        cout << "=========================================\n";
        cout << "1. Standard Room - RM150/night\n";
        cout << "2. Deluxe Room   - RM200/night\n";
        cout << "3. Suite Room    - RM300/night\n";
        cout << "-----------------------------------------\n";

        cout << "Enter Room Type (1-3): ";
        cin >> roomType;

        cout << "Enter number of nights: ";
        cin >> nights;

        // ✅ Corrected input validation
        if (roomType < 1  roomType > 3  nights <= 0) {
            cout << "INVALID INPUT. Try again.\n";
            continue;
        }

        double price = getPrice(roomType);

        double subtotal, discount, afterDiscount;
        computeAmounts(price, nights, subtotal, discount, afterDiscount);

        double promoDiscount = applyPromo(afterDiscount);
        double finalTotal = afterDiscount - promoDiscount;

        displaySummary(price, nights, subtotal, discount, promoDiscount, finalTotal);

        displayMessage(finalTotal);

        // ✅ Update overall total using pass-by-reference
        updateOverallTotal(finalTotal, overallTotal);

        cout << "\nDo you want to book again? (Y/N): ";
        cin >> repeat;

    } while (repeat == 'Y' || repeat == 'y');

    cout << "\n=========================================\n";
    cout << "OVERALL TOTAL FOR ALL BOOKINGS: RM "
        << fixed << setprecision(2) << overallTotal << endl;
    cout << "=========================================\n";

  
        cout << "\nThank you! Have a great day!\n";

    return 0;
}