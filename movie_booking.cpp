#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
using namespace std;

class Movie {
    int id;
    string title;
    int duration;
    string rating;

public:
    Movie(int i, string t, int d, string r)
        : id(i), title(t), duration(d), rating(r) {}

    string getTitle() const { return title; }
};

class Seat {
protected:
    int seatNo;
    bool booked;

public:
    Seat(int n) : seatNo(n), booked(false) {}

    virtual double getPrice() const = 0;
    virtual string getType() const = 0;

    void book() {
        if (booked) throw runtime_error("Seat already booked");
        booked = true;
    }

    void unbook() { booked = false; }

    bool isBooked() const { return booked; }
    int getSeatNo() const { return seatNo; }

    virtual ~Seat() {}
};

class NormalSeat : public Seat {
public:
    NormalSeat(int n) : Seat(n) {}

    double getPrice() const override { return 150.0; }
    string getType() const override { return "Normal"; }
};

class PremiumSeat : public Seat {
public:
    PremiumSeat(int n) : Seat(n) {}

    double getPrice() const override { return 300.0; }
    string getType() const override { return "Premium"; }
};

class Screen {
    vector<Seat*> seats;

public:
    void addSeat(Seat* seat) {
        seats.push_back(seat);
    }

    Seat* getSeat(int seatNo) {
        for (auto s : seats) {
            if (s->getSeatNo() == seatNo)
                return s;
        }
        throw runtime_error("Seat not found");
    }

    void showSeats() const {
        for (auto s : seats) {
            cout << "Seat " << s->getSeatNo()
                 << " [" << s->getType() << "] "
                 << (s->isBooked() ? "BOOKED" : "AVAILABLE") << endl;
        }
    }
};

class Show {
    Movie* movie;
    Screen* screen;
    string time;

public:
    Show(Movie* m, Screen* s, string t)
        : movie(m), screen(s), time(t) {}

    Screen* getScreen() const { return screen; }
    string getMovieName() const { return movie->getTitle(); }
};

class Ticket {
    static int nextId;
    int ticketId;
    string movieName;
    int seatNo;
    double price;

public:
    Ticket(string m, int s, double p)
        : movieName(m), seatNo(s), price(p) {
        ticketId = ++nextId;
    }

    void show() const {
        cout << "Ticket ID: " << ticketId
             << " | Movie: " << movieName
             << " | Seat: " << seatNo
             << " | Price: " << price << endl;
    }
};

int Ticket::nextId = 500;

class User {
    string name;
    vector<Ticket> tickets;

public:
    User(string n) : name(n) {}

    void addTicket(const Ticket& t) {
        tickets.push_back(t);
    }

    void showTickets() const {
        cout << "\nUser: " << name << endl;
        for (const auto& t : tickets)
            t.show();
    }
};

class BookingSystem {
public:
    Ticket bookSeat(User& user, Show& show, int seatNo) {
        Seat* seat = show.getScreen()->getSeat(seatNo);
        seat->book();

        Ticket t(show.getMovieName(), seatNo, seat->getPrice());
        user.addTicket(t);

        return t;
    }

    void cancelSeat(Show& show, int seatNo) {
        Seat* seat = show.getScreen()->getSeat(seatNo);
        seat->unbook();
    }
};


int main() {
    Movie movie(1, "Inception", 148, "PG-13");

    Screen screen;
    screen.addSeat(new NormalSeat(1));
    screen.addSeat(new NormalSeat(2));
    screen.addSeat(new PremiumSeat(3));
    screen.addSeat(new PremiumSeat(4));

    Show show(&movie, &screen, "7:00 PM");

    User user("Harsh");
    BookingSystem system;

    try {
        system.bookSeat(user, show, 3);
        system.bookSeat(user, show, 1);
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    screen.showSeats();
    user.showTickets();

    return 0;
}
