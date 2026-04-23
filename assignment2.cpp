#include <iostream>
#include <string>
#include "IVehicle.h"
#include "IUser.h"
#include "IListable.h"
#include "ISearchable.h"
using namespace std;

// Engine  (unchanged from A1, + operator overloads)
class Engine {
private:
    int power;
    int engineSize;
    string fuelKind;
    int pistonCount;
    const string engineCode;

public:
    Engine() : power(100), engineSize(1300), fuelKind("Petrol"),
               pistonCount(4), engineCode("E-0") {}

    Engine(int p, int s, string f, int pc, string code)
        : power(p), engineSize(s), fuelKind(f),
          pistonCount(pc), engineCode(code) {}

    Engine(const Engine &e)
        : power(e.power), engineSize(e.engineSize),
          fuelKind(e.fuelKind), pistonCount(e.pistonCount),
          engineCode(e.engineCode) {}

    int getPower() const { return power; }
    int getSize() const  { return engineSize; }
    string getFuel() const { return fuelKind; }

    void show() const {
        cout << "Engine " << engineCode << " " << power << "HP " << fuelKind << endl;
    }

    // == compares two engines by power and size
    bool operator==(const Engine &other) const {
        return power == other.power && engineSize == other.engineSize;
    }

    // << stream output for Engine
    friend ostream &operator<<(ostream &out, const Engine &e) {
        out << "Engine[" << e.engineCode << " " << e.power << "HP " << e.engineSize << "cc " << e.fuelKind << "]";
        return out;
    }

    // + combines two engines into a bigger hypothetical spec (used for display/comparison)
    Engine operator+(const Engine &other) const {
        return Engine(power + other.power, engineSize + other.engineSize,
                      fuelKind, pistonCount + other.pistonCount, "E-combined");
    }
};

// Gearbox  (unchanged from A1, + operator overloads)
class Gearbox {
private:
    string gearType;
    int totalGears;
    bool automaticMode;
    string brandName;
    const string boxCode;

public:
    Gearbox() : gearType("Manual"), totalGears(5),
                automaticMode(false), brandName("Honda"), boxCode("T-0") {}

    Gearbox(string t, int g, bool a, string b, string code)
        : gearType(t), totalGears(g), automaticMode(a), brandName(b), boxCode(code) {}

    Gearbox(const Gearbox &g)
        : gearType(g.gearType), totalGears(g.totalGears),
          automaticMode(g.automaticMode), brandName(g.brandName), boxCode(g.boxCode) {}

    string getType() const { return gearType; }
    int getGears() const   { return totalGears; }

    void show() const {
        cout << "Gearbox " << boxCode << " " << gearType << " " << totalGears << "-speed" << endl;
    }

    // == compares by type and gear count
    bool operator==(const Gearbox &other) const {
        return gearType == other.gearType && totalGears == other.totalGears;
    }

    // << stream output for Gearbox
    friend ostream &operator<<(ostream &out, const Gearbox &g) {
        out << "Gearbox[" << g.boxCode << " " << g.gearType << " " << g.totalGears << "-spd]";
        return out;
    }
};

// Inheritance relationship 1: Vehicle -> IVehicle
class Vehicle : public IVehicle {
protected:
    string company;
    string vehicleModel;
    int modelYear;
    double vehiclePrice;
    int kmDriven;

    static int totalVehicles;

public:
    Vehicle() : company("X"), vehicleModel("Y"), modelYear(0),
                vehiclePrice(0), kmDriven(0) {
        totalVehicles++;
    }

    Vehicle(string c, string m, int y, double p, int km)
        : company(c), vehicleModel(m), modelYear(y),
          vehiclePrice(p), kmDriven(km) {
        totalVehicles++;
    }

    Vehicle(const Vehicle &v)
        : company(v.company), vehicleModel(v.vehicleModel),
          modelYear(v.modelYear), vehiclePrice(v.vehiclePrice),
          kmDriven(v.kmDriven) {
        totalVehicles++;
    }

    virtual ~Vehicle() {}

    // pure virtual from IVehicle — each subclass must implement
    virtual void displayDetails() const = 0;
    virtual string getType() const = 0;

    double getPrice() const override { return vehiclePrice; }
    void changePrice(double p) { vehiclePrice = p; }

    bool sameCompany(string name) const override {
        return company == name;
    }

    string getCompany() const    { return company; }
    string getModel() const      { return vehicleModel; }
    int getYear() const          { return modelYear; }
    int getKm() const            { return kmDriven; }

    static int getTotal() { return totalVehicles; }

    // == compares two vehicles by company and model
    bool operator==(const Vehicle &other) const {
        return company == other.company && vehicleModel == other.vehicleModel
               && modelYear == other.modelYear;
    }

    // << stream output for Vehicle
    friend ostream &operator<<(ostream &out, const Vehicle &v) {
        out << v.company << " " << v.vehicleModel << " (" << v.modelYear << ") PKR " << v.vehiclePrice;
        return out;
    }

    // >> reads basic vehicle info from input
    friend istream &operator>>(istream &in, Vehicle &v) {
        cout << "Company: "; in >> v.company;
        cout << "Model: ";   in >> v.vehicleModel;
        cout << "Year: ";    in >> v.modelYear;
        cout << "Price: ";   in >> v.vehiclePrice;
        cout << "KM: ";      in >> v.kmDriven;
        return in;
    }
};

int Vehicle::totalVehicles = 0;

// Car  — inherits Vehicle
class Car : public Vehicle {
private:
    Engine carEngine;
    Gearbox carGearbox;
    int doorCount;
    string bodyStyle;

    static int howManyCars;

public:
    Car() : Vehicle(), doorCount(4), bodyStyle("Sedan") {
        howManyCars++;
    }

    Car(string c, string m, int y, double p, int km,
        Engine e, Gearbox g, int doors = 4, string body = "Sedan")
        : Vehicle(c, m, y, p, km), carEngine(e), carGearbox(g),
          doorCount(doors), bodyStyle(body) {
        howManyCars++;
    }

    Car(const Car &c)
        : Vehicle(c), carEngine(c.carEngine), carGearbox(c.carGearbox),
          doorCount(c.doorCount), bodyStyle(c.bodyStyle) {
        howManyCars++;
    }

    // overrides pure virtual — polymorphism in action
    void displayDetails() const override {
        cout << "CAR: " << company << " " << vehicleModel << " " << modelYear
             << " | Price: " << vehiclePrice << " | " << bodyStyle << " " << doorCount << "-door" << endl;
        carEngine.show();
        carGearbox.show();
    }

    string getType() const override { return "Car"; }

    Engine getEngine() const  { return carEngine; }
    Gearbox getGearbox() const { return carGearbox; }

    static int totalCars() { return howManyCars; }

    // == checks same car (company + model + year)
    bool operator==(const Car &other) const {
        return company == other.company && vehicleModel == other.vehicleModel
               && modelYear == other.modelYear;
    }

    // << stream output for Car
    friend ostream &operator<<(ostream &out, const Car &c) {
        out << "Car[" << c.company << " " << c.vehicleModel << " " << c.modelYear
            << " PKR" << c.vehiclePrice << " " << c.bodyStyle << "]";
        return out;
    }

    // friend function — needs private carEngine/carGearbox
    // justified: comparing two cars' full mechanical specs without exposing getters for every field
    friend bool sameMechanics(const Car &a, const Car &b);
};

int Car::howManyCars = 0;

bool sameMechanics(const Car &a, const Car &b) {
    return a.carEngine == b.carEngine && a.carGearbox == b.carGearbox;
}

// ElectricCar  — inherits Car
// Inheritance relationship 3: ElectricCar -> Car -> Vehicle -> IVehicle
class ElectricCar : public Car {
private:
    int batteryKwh;
    int rangeKm;
    int chargeTimeHrs;

public:
    ElectricCar() : Car(), batteryKwh(40), rangeKm(300), chargeTimeHrs(8) {}

    ElectricCar(string c, string m, int y, double p, int km,
                Engine e, Gearbox g, int batt, int range, int charge)
        : Car(c, m, y, p, km, e, g), batteryKwh(batt),
          rangeKm(range), chargeTimeHrs(charge) {}

    // overrides Car's displayDetails — polymorphism
    void displayDetails() const override {
        cout << "ELECTRIC CAR: " << company << " " << vehicleModel << " " << modelYear
             << " | Price: " << vehiclePrice << " | Battery: " << batteryKwh
             << "kWh | Range: " << rangeKm << "km" << endl;
    }

    string getType() const override { return "ElectricCar"; }

    // << stream output
    friend ostream &operator<<(ostream &out, const ElectricCar &ec) {
        out << "ElectricCar[" << ec.company << " " << ec.vehicleModel
            << " " << ec.batteryKwh << "kWh " << ec.rangeKm << "km range]";
        return out;
    }
};

// SUV  — inherits Car
// Inheritance relationship 4: SUV -> Car -> Vehicle -> IVehicle
class SUV : public Car {
private:
    bool fourWheelDrive;
    int groundClearance;
    int seatingCapacity;

public:
    SUV() : Car(), fourWheelDrive(false), groundClearance(200), seatingCapacity(7) {}

    SUV(string c, string m, int y, double p, int km,
        Engine e, Gearbox g, bool fwd, int gc, int seats)
        : Car(c, m, y, p, km, e, g), fourWheelDrive(fwd),
          groundClearance(gc), seatingCapacity(seats) {}

    // overrides to show SUV-specific info — polymorphism
    void displayDetails() const override {
        cout << "SUV: " << company << " " << vehicleModel << " " << modelYear
             << " | Price: " << vehiclePrice << " | Seats: " << seatingCapacity
             << " | 4WD: " << (fourWheelDrive ? "Yes" : "No") << endl;
        getEngine().show();
    }

    string getType() const override { return "SUV"; }
};

// Bike  — inherits Vehicle
// Inheritance relationship 5: Bike -> Vehicle -> IVehicle
class Bike : public Vehicle {
protected:
    Engine bikeEngine;
    string bikeCategory;
    bool hasGear;

    static int totalBikes;

public:
    Bike() : Vehicle(), bikeCategory("Standard"), hasGear(true) {
        totalBikes++;
    }

    Bike(string c, string m, int y, double p, int km,
         Engine e, string cat, bool gear)
        : Vehicle(c, m, y, p, km), bikeEngine(e),
          bikeCategory(cat), hasGear(gear) {
        totalBikes++;
    }

    Bike(const Bike &b)
        : Vehicle(b), bikeEngine(b.bikeEngine),
          bikeCategory(b.bikeCategory), hasGear(b.hasGear) {
        totalBikes++;
    }

    // overrides pure virtual — polymorphism
    void displayDetails() const override {
        cout << "BIKE: " << company << " " << vehicleModel << " " << modelYear
             << " | Price: " << vehiclePrice << " | " << bikeCategory
             << " | Geared: " << (hasGear ? "Yes" : "No") << endl;
        bikeEngine.show();
    }

    string getType() const override { return "Bike"; }

    static int totalBikeCount() { return totalBikes; }

    // == compares by company and model
    bool operator==(const Bike &other) const {
        return company == other.company && vehicleModel == other.vehicleModel;
    }

    // << stream output
    friend ostream &operator<<(ostream &out, const Bike &b) {
        out << "Bike[" << b.company << " " << b.vehicleModel << " " << b.modelYear
            << " PKR" << b.vehiclePrice << "]";
        return out;
    }
};

int Bike::totalBikes = 0;

// SportsBike  — inherits Bike
// Inheritance relationship 6: SportsBike -> Bike -> Vehicle -> IVehicle
class SportsBike : public Bike {
private:
    int topSpeedKmh;
    bool hasTraction;

public:
    SportsBike() : Bike(), topSpeedKmh(200), hasTraction(false) {}

    SportsBike(string c, string m, int y, double p, int km,
               Engine e, int speed, bool traction)
        : Bike(c, m, y, p, km, e, "Sports", true),
          topSpeedKmh(speed), hasTraction(traction) {}

    // overrides Bike's displayDetails — polymorphism
    void displayDetails() const override {
        cout << "SPORTS BIKE: " << company << " " << vehicleModel << " " << modelYear
             << " | Price: " << vehiclePrice << " | Top Speed: " << topSpeedKmh
             << "kmh | Traction: " << (hasTraction ? "Yes" : "No") << endl;
        bikeEngine.show();
    }

    string getType() const override { return "SportsBike"; }
};


// Listing  — inherits IListable
// Inheritance relationship 7: Listing -> IListable
class Listing : public IListable {
private:
    int listingNumber;
    Vehicle *vehicleRef;   // pointer so it can hold Car or Bike (polymorphism)
    bool approved;
    string sellerName;
    double askingPrice;

    static int totalListings;

public:
    Listing() : listingNumber(0), vehicleRef(nullptr),
                approved(false), sellerName(""), askingPrice(0) {
        totalListings++;
    }

    Listing(int n, Vehicle *v, string s, double price)
        : listingNumber(n), vehicleRef(v),
          approved(false), sellerName(s), askingPrice(price) {
        totalListings++;
    }

    Listing(const Listing &l)
        : listingNumber(l.listingNumber), vehicleRef(l.vehicleRef),
          approved(l.approved), sellerName(l.sellerName),
          askingPrice(l.askingPrice) {
        totalListings++;
    }

    void approve() override  { approved = true; }
    void remove() override   { approved = false; }
    bool isActive() const override { return approved; }

    void show() const override {
        if (approved && vehicleRef != nullptr) {
            vehicleRef->displayDetails();   // virtual dispatch — polymorphism
            cout << "Seller: " << sellerName << " | Asking: " << askingPrice << endl;
        }
    }

    Vehicle* getVehicle() const    { return vehicleRef; }
    string getSellerName() const   { return sellerName; }
    int getListingNo() const       { return listingNumber; }
    double getAskingPrice() const  { return askingPrice; }

    static int total() { return totalListings; }

    // == compares listings by number
    bool operator==(const Listing &other) const {
        return listingNumber == other.listingNumber;
    }

    // + merges two listings into a bundle (e.g., combined asking price, same seller)
    // justified: buyer wants to bundle two vehicles in one deal
    Listing operator+(const Listing &other) const {
        Listing bundled;
        bundled.listingNumber = listingNumber * 100 + other.listingNumber;
        bundled.sellerName = sellerName;
        bundled.askingPrice = askingPrice + other.askingPrice;
        bundled.approved = approved && other.approved;
        bundled.vehicleRef = vehicleRef;
        return bundled;
    }

    // << stream output for Listing
    friend ostream &operator<<(ostream &out, const Listing &l) {
        out << "Listing[#" << l.listingNumber << " by " << l.sellerName
            << " PKR" << l.askingPrice << " " << (l.approved ? "LIVE" : "PENDING") << "]";
        return out;
    }

    // friend class — Admin needs to inspect private fields for audit
    friend class Admin;
};

int Listing::totalListings = 0;

// User  — base class inheriting IUser
// Inheritance relationship 8: User -> IUser
class User : public IUser {
protected:
    int userId;
    string fullName;
    string emailId;
    string contactNo;
    const string roleName;

public:
    User(string role) : userId(0), fullName(""), emailId(""),
                        contactNo(""), roleName(role) {}

    User(int id, string name, string email, string contact, string role)
        : userId(id), fullName(name), emailId(email),
          contactNo(contact), roleName(role) {}

    virtual ~User() {}

    // pure virtual from IUser
    virtual void displayDetails() const = 0;

    void show() const {
        cout << roleName << " [" << userId << "] " << fullName << endl;
    }

    string getRole() const override { return roleName; }
    int getId() const override      { return userId; }
    string getName() const          { return fullName; }

    // == compares users by id
    bool operator==(const User &other) const {
        return userId == other.userId;
    }

    // << stream output
    friend ostream &operator<<(ostream &out, const User &u) {
        out << u.roleName << "[" << u.userId << " " << u.fullName << "]";
        return out;
    }

    // >> reads user info from input
    friend istream &operator>>(istream &in, User &u) {
        cout << "ID: ";      in >> u.userId;
        cout << "Name: ";    in >> u.fullName;
        cout << "Email: ";   in >> u.emailId;
        cout << "Contact: "; in >> u.contactNo;
        return in;
    }
};

// Buyer  — inherits User
// Inheritance relationship 9: Buyer -> User -> IUser
class Buyer : public User {
private:
    Listing savedListings[10];
    int savedCount;
    int age;
    string cityName;
    double maxBudget;

public:
    Buyer() : User("Buyer"), savedCount(0), age(0), cityName(""), maxBudget(0) {}

    Buyer(int id, string name, string email, string contact,
          int ag, string city, double budget)
        : User(id, name, email, contact, "Buyer"),
          savedCount(0), age(ag), cityName(city), maxBudget(budget) {}

    // overrides pure virtual
    void displayDetails() const override {
        cout << "BUYER: " << fullName << " | City: " << cityName
             << " | Budget: " << maxBudget << " | Saved: " << savedCount << endl;
    }

    void saveListing(Listing l) {
        if (savedCount < 10) {
            savedListings[savedCount] = l;
            savedCount++;
        }
    }

    void showSaved() const {
        for (int i = 0; i < savedCount; i++)
            savedListings[i].show();
    }

    double getBudget() const { return maxBudget; }

    // == compares buyers by id
    bool operator==(const Buyer &other) const {
        return userId == other.userId;
    }

    // + merges two buyers' wishlists (combined saved count shown)
    // justified: joint purchase scenario where two buyers share a combined wishlist view
    int operator+(const Buyer &other) const {
        return savedCount + other.savedCount;
    }
};

// Seller  — inherits User
// Inheritance relationship 10: Seller -> User -> IUser
class Seller : public User {
private:
    Listing myAds[10];
    int adCount;
    double rating;
    int carsSold;
    bool verifiedSeller;

public:
    Seller() : User("Seller"), adCount(0), rating(0.0),
               carsSold(0), verifiedSeller(false) {}

    Seller(int id, string name, string email, string contact,
           double rat, bool verified)
        : User(id, name, email, contact, "Seller"),
          adCount(0), rating(rat), carsSold(0), verifiedSeller(verified) {}

    // overrides pure virtual
    void displayDetails() const override {
        cout << "SELLER: " << fullName << " | Rating: " << rating
             << " | Verified: " << (verifiedSeller ? "Yes" : "No")
             << " | Ads: " << adCount << endl;
    }

    void addAd(Listing l) {
        if (adCount < 10) {
            myAds[adCount] = l;
            adCount++;
        }
    }

    void showAds() const {
        for (int i = 0; i < adCount; i++)
            myAds[i].show();
    }

    double getRating() const { return rating; }

    // == compares sellers by id
    bool operator==(const Seller &other) const {
        return userId == other.userId;
    }

    // + combines two sellers' ad counts (useful for reporting)
    int operator+(const Seller &other) const {
        return adCount + other.adCount;
    }

    // friend function — needs private rating and verifiedSeller
    // justified: Marketplace needs to rank sellers without exposing all private fields via getters
    friend void printSellerStats(const Seller &s);
};

void printSellerStats(const Seller &s) {
    cout << "SellerStats[" << s.fullName << " rating=" << s.rating
         << " verified=" << s.verifiedSeller << " sold=" << s.carsSold << "]" << endl;
}

// Admin  — inherits User
// Inheritance relationship 11: Admin -> User -> IUser
class Admin : public User {
private:
    int accessLevel;
    int actionCount;
    bool mainAdmin;
    const string adminCode;
    int removedAds;

public:
    Admin() : User("Admin"), accessLevel(1), actionCount(0),
              mainAdmin(false), adminCode("ADM-0"), removedAds(0) {}

    Admin(int id, string name, string email, string contact,
          int level, bool main, string code)
        : User(id, name, email, contact, "Admin"),
          accessLevel(level), actionCount(0),
          mainAdmin(main), adminCode(code), removedAds(0) {}

    // overrides pure virtual
    void displayDetails() const override {
        cout << "ADMIN: " << fullName << " | Level: " << accessLevel
             << " | Code: " << adminCode << " | Actions: " << actionCount << endl;
    }

    void approveAd(Listing &l) {
        l.approve();
        actionCount++;
    }

    void removeAd(Listing &l) {
        l.remove();
        removedAds++;
        actionCount++;
    }

    // Admin is a friend of Listing — needs to read listingNumber and askingPrice for audit logs
    void auditListing(const Listing &l) const {
        cout << "AUDIT #" << l.listingNumber << " seller=" << l.sellerName
             << " price=" << l.askingPrice << " active=" << l.approved << endl;
    }

    // == compares admins by id
    bool operator==(const Admin &other) const {
        return userId == other.userId;
    }
};

// PremiumSeller  — inherits Seller
// Inheritance relationship 12: PremiumSeller -> Seller -> User -> IUser
class PremiumSeller : public Seller {
private:
    int adsAllowed;
    string subscriptionTier;
    double commissionRate;

public:
    PremiumSeller() : Seller(), adsAllowed(50), subscriptionTier("Gold"), commissionRate(0.02) {}

    PremiumSeller(int id, string name, string email, string contact,
                  double rat, int ads, string tier, double comm)
        : Seller(id, name, email, contact, rat, true),
          adsAllowed(ads), subscriptionTier(tier), commissionRate(comm) {}

    // overrides Seller's displayDetails — polymorphism
    void displayDetails() const override {
        cout << "PREMIUM SELLER: " << fullName << " | Tier: " << subscriptionTier
             << " | Ads Allowed: " << adsAllowed
             << " | Commission: " << commissionRate * 100 << "%" << endl;
    }

    string getTier() const { return subscriptionTier; }
};

// Marketplace  — inherits ISearchable
// Inheritance relationship 13: Marketplace -> ISearchable
class Marketplace : public ISearchable {
private:
    Listing allAds[20];
    int adTotal;
    string marketName;
    string location;
    bool running;

public:
    Marketplace() : adTotal(0), marketName("PakCars"), location("Karachi"), running(true) {}

    Marketplace(string name, string loc)
        : adTotal(0), marketName(name), location(loc), running(true) {}

    void addAd(Listing l) {
        if (adTotal < 20) {
            allAds[adTotal] = l;
            adTotal++;
        }
    }

    void deleteAd(int index) {
        if (index >= 0 && index < adTotal)
            allAds[index].remove();
    }

    // overrides pure virtual from ISearchable — polymorphism
    void showAll() const override {
        cout << "--- " << marketName << " Listings ---" << endl;
        for (int i = 0; i < adTotal; i++)
            allAds[i].show();
    }

    // overrides pure virtual from ISearchable
    void search(string query) const override {
        cout << "--- Search: " << query << " ---" << endl;
        for (int i = 0; i < adTotal; i++) {
            Vehicle *v = allAds[i].getVehicle();
            if (v != nullptr && v->sameCompany(query))
                allAds[i].show();
        }
    }

    int count() const override { return adTotal; }

    Listing &getAd(int index) { return allAds[index]; }

    // == compares two marketplaces by name
    bool operator==(const Marketplace &other) const {
        return marketName == other.marketName;
    }

    // << stream output
    friend ostream &operator<<(ostream &out, const Marketplace &m) {
        out << "Marketplace[" << m.marketName << " " << m.location
            << " ads=" << m.adTotal << "]";
        return out;
    }

    // friend function — accesses private allAds array directly for bulk reporting
    // justified: external reporting module needs raw array access without copying
    friend void generateMarketReport(const Marketplace &m);
};

void generateMarketReport(const Marketplace &m) {
    cout << "=== Market Report: " << m.marketName << " ===" << endl;
    cout << "Location: " << m.location << endl;
    cout << "Total listings: " << m.adTotal << endl;
    int active = 0;
    for (int i = 0; i < m.adTotal; i++)
        if (m.allAds[i].isActive()) active++;
    cout << "Active listings: " << active << endl;
}

// global operator overload examples

bool operator==(const Listing &l, const Buyer &b) {
    return l.getAskingPrice() <= b.getBudget();
}

// Function overloading demo (Polymorphism)
void printInfo(const User &u) {
    u.displayDetails();
}

void printInfo(const Vehicle &v) {
    v.displayDetails();
}

void printInfo(const Listing &l) {
    l.show();
}

// main
int main() {

    Engine e1(130, 1300, "Petrol", 4, "E1");
    Engine e2(180, 1800, "Diesel", 4, "E2");
    Engine e3(100, 125,  "Petrol", 1, "E3");

    Gearbox g1("Manual",    5, false, "Honda",   "T1");
    Gearbox g2("Automatic", 6, true,  "Toyota",  "T2");

    // Car objects
    Car car1("Toyota", "Corolla",  2020, 3500000, 50000, e1, g1);
    Car car2("Honda",  "Civic",    2022, 4200000, 20000, e2, g2);
    Car car3("Toyota", "Corolla",  2020, 3500000, 50000, e1, g1); // same as car1

    SUV suv1("Toyota", "Fortuner", 2023, 9000000, 5000, e2, g2, true, 210, 7);

    ElectricCar ec1("BYD", "Atto3", 2024, 8500000, 0,
                    Engine(0, 0, "Electric", 0, "EE1"), g2, 60, 400, 6);

    // Bike objects
    Bike bike1("Honda", "CB150F", 2021, 350000, 15000, e3, "Commuter", true);
    SportsBike sb1("Yamaha", "R15", 2023, 950000, 3000,
                   Engine(155, 155, "Petrol", 1, "E4"), 135, true);

    // Users
    Buyer buyer1(1, "Ali",  "ali@mail.com",  "03001234567", 25, "Karachi", 5000000);
    Buyer buyer2(2, "Sara", "sara@mail.com", "03119876543", 30, "Lahore",  9000000);

    Seller seller1(10, "Raza", "raza@mail.com", "03331112233", 4.5, true);
    PremiumSeller pseller1(11, "Khan Motors", "khan@mail.com", "03441234567", 4.9, 50, "Gold", 0.015);

    Admin admin1(99, "SuperAdmin", "admin@pakcars.com", "03009999999", 5, true, "ADM-1");

    // Listings
    Listing ad1(1, &car1, "Raza",  car1.getPrice());
    Listing ad2(2, &suv1, "Raza",  suv1.getPrice());
    Listing ad3(3, &bike1,"Khan",  bike1.getPrice());
    Listing ad4(4, &ec1,  "Khan",  ec1.getPrice());
    Listing ad5(5, &sb1,  "Raza",  sb1.getPrice());

    // Marketplace
    Marketplace market("PakCars", "Karachi");
    market.addAd(ad1);
    market.addAd(ad2);
    market.addAd(ad3);
    market.addAd(ad4);
    market.addAd(ad5);

    // seller adds ads
    seller1.addAd(ad1);
    seller1.addAd(ad2);

    int choice;

    do {
        cout << "\n0=Exit 1=Approve 2=ShowAll 3=Search 4=SaveCar"
             << " 5=UserInfo 6=Report 7=Audit 8=SellerStats 9=Compare\n";
        cin >> choice;

        if (choice == 1) {
            admin1.approveAd(market.getAd(0));
            admin1.approveAd(market.getAd(1));
            admin1.approveAd(market.getAd(2));
            admin1.approveAd(market.getAd(3));
            admin1.approveAd(market.getAd(4));
            cout << "All ads approved" << endl;
        }
        else if (choice == 2) {
            market.showAll();
        }
        else if (choice == 3) {
            string name;
            cout << "Company name: ";
            cin >> name;
            market.search(name);
        }
        else if (choice == 4) {
            buyer1.saveListing(market.getAd(0));
            cout << "Saved to buyer1" << endl;
        }
        else if (choice == 5) {
            // function overloading
            printInfo(buyer1);
            printInfo(seller1);
            printInfo(admin1);
            printInfo(car1);
            printInfo(bike1);
        }
        else if (choice == 6) {
            generateMarketReport(market);
        }
        else if (choice == 7) {
            admin1.auditListing(market.getAd(0));
            admin1.auditListing(market.getAd(1));
        }
        else if (choice == 8) {
            printSellerStats(seller1);
        }
        else if (choice == 9) {
            // operator overloading demos
            cout << "--- Operator Overloading Demos ---" << endl;

            // == on Car
            if (car1 == car3)
                cout << "car1 == car3 (same vehicle)" << endl;

            // == on Engine
            Engine ecopy = car1.getEngine();
            if (ecopy == car3.getEngine())
                cout << "car1 engine == car3 engine" << endl;

            // == on User
            if (buyer1 == buyer1)
                cout << "buyer1 == buyer1 (same user)" << endl;

            // == on Listing
            if (ad1 == ad1)
                cout << "ad1 == ad1 (same listing)" << endl;

            // == on Marketplace
            Marketplace m2("PakCars", "Lahore");
            if (market == m2)
                cout << "same marketplace name" << endl;
            else
                cout << "different marketplace" << endl;

            // + on Engine
            Engine combined = e1 + e2;
            cout << "Combined engine: " << combined << endl;

            // + on Listing (bundle)
            Listing bundle = ad1 + ad2;
            cout << "Bundle: " << bundle << endl;

            // + on Buyer (wishlist count)
            buyer2.saveListing(market.getAd(1));
            int totalSaved = buyer1 + buyer2;
            cout << "Combined saved count: " << totalSaved << endl;

            // + on Seller (ad count)
            int totalAds = seller1 + seller1;
            cout << "Combined seller ad count: " << totalAds << endl;

            // << on various types
            cout << car1 << endl;
            cout << bike1 << endl;
            cout << seller1 << endl;
            cout << buyer1 << endl;
            cout << market << endl;
            cout << ad1 << endl;
            cout << e1 << endl;
            cout << g1 << endl;
            cout << ec1 << endl;
            cout << sb1 << endl;

            // global operator == (listing fits buyer budget?)
            if (ad3 == buyer1)
                cout << "Bike listing fits buyer1 budget" << endl;

            // friend function sameMechanics
            if (sameMechanics(car1, car3))
                cout << "car1 and car3 have same mechanics" << endl;
        }

    } while (choice != 0);

    cout << "Total vehicles created: " << Vehicle::getTotal() << endl;
    cout << "Total cars: " << Car::totalCars() << endl;
    cout << "Total bikes: " << Bike::totalBikeCount() << endl;
    cout << "Total listings: " << Listing::total() << endl;

    return 0;
}