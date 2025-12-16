/*
 * Meno: Viktoria
 * Priezvisko: Pupcsik
 
 * 
 * Program pre správu zreťazeného zoznamu študentov
 */

#include <iostream>
#include <string>

using namespace std;

// Trieda Student obsahujúca atribúty meno, priezvisko a imatrikulačné číslo
class Student {
public:
    string meno;
    string priezvisko;
    string imatrikulacneCislo;
    
    // Konštruktor
    Student(string m = "", string p = "", string ic = "") 
        : meno(m), priezvisko(p), imatrikulacneCislo(ic) {}
};

// Prvok zreťazeného zoznamu
class PrvokZoznamu {
public:
    Student obsah;              // Atribút obsah typu Student
    PrvokZoznamu* predchadzajuci;  // Ukazovateľ na predchádzajúci prvok
    PrvokZoznamu* dalsi;        // Ukazovateľ na nasledujúci prvok
    
    // Konštruktor
    PrvokZoznamu(Student s) 
        : obsah(s), predchadzajuci(nullptr), dalsi(nullptr) {}
};

// Globálna premenná pre začiatok zoznamu
PrvokZoznamu* zaciatok = nullptr;

// Funkcia na vyhľadanie študenta podľa imatrikulačného čísla
PrvokZoznamu* najdiPodlaImatrikulacnehoCisla(string ic) {
    PrvokZoznamu* aktualny = zaciatok;
    while (aktualny != nullptr) {
        if (aktualny->obsah.imatrikulacneCislo == ic) {
            return aktualny;
        }
        aktualny = aktualny->dalsi;
    }
    return nullptr;
}

// Funkcia pre zadaní "1" - pridanie alebo aktualizácia študenta
void pridajAleboAktualizujStudenta() {
    string imatrikulacneCislo, meno, priezvisko;
    
    cout << "Zadajte imatrikulačné číslo: ";
    cin >> imatrikulacneCislo;
    
    cout << "Zadajte meno: ";
    cin >> meno;
    
    cout << "Zadajte priezvisko: ";
    cin >> priezvisko;
    
    // Vyhľadanie, či už existuje študent s týmto imatrikulačným číslom
    PrvokZoznamu* existujuci = najdiPodlaImatrikulacnehoCisla(imatrikulacneCislo);
    
    if (existujuci != nullptr) {
        // Ak študent už existuje, nahradíme jeho meno a priezvisko
        existujuci->obsah.meno = meno;
        existujuci->obsah.priezvisko = priezvisko;
        cout << "Študent bol aktualizovaný." << endl;
    } else {
        // Vytvoríme nový objekt Student
        Student novyStudent(meno, priezvisko, imatrikulacneCislo);
        
        // Vytvoríme nový prvok zoznamu
        PrvokZoznamu* novyPrvok = new PrvokZoznamu(novyStudent);
        
        // Pridáme prvok na začiatok zoznamu
        if (zaciatok == nullptr) {
            zaciatok = novyPrvok;
        } else {
            novyPrvok->dalsi = zaciatok;
            zaciatok->predchadzajuci = novyPrvok;
            zaciatok = novyPrvok;
        }
        
        cout << "Študent bol pridaný." << endl;
    }
}

// Funkcia pre zadaní "2" - vyhľadanie podľa priezviska
void vyhladajPodlaPriezviska() {
    string priezvisko;
    
    cout << "Zadajte priezvisko: ";
    cin >> priezvisko;
    
    PrvokZoznamu* aktualny = zaciatok;
    bool nasiel = false;
    
    // Prechádzame celým zoznamom a hľadáme zhody
    while (aktualny != nullptr) {
        if (aktualny->obsah.priezvisko == priezvisko) {
            // Vypíšeme obsah nájdeného prvku
            cout << "Nájdený študent:" << endl;
            cout << "  Meno: " << aktualny->obsah.meno << endl;
            cout << "  Priezvisko: " << aktualny->obsah.priezvisko << endl;
            cout << "  Imatrikulačné číslo: " << aktualny->obsah.imatrikulacneCislo << endl;
            nasiel = true;
        }
        aktualny = aktualny->dalsi;
    }
    
    // Ak sme nenašli žiadny prvok, vypíšeme správu
    if (!nasiel) {
        cout << "Prvok s priezviskom '" << priezvisko << "' sa nenašiel." << endl;
    }
}

// Funkcia pre zadaní "3" - vyhľadanie podľa imatrikulačného čísla
void vyhladajPodlaImatrikulacnehoCisla() {
    string imatrikulacneCislo;
    
    cout << "Zadajte imatrikulačné číslo: ";
    cin >> imatrikulacneCislo;
    
    // Vyhľadáme prvok s daným imatrikulačným číslom
    PrvokZoznamu* najdeny = najdiPodlaImatrikulacnehoCisla(imatrikulacneCislo);
    
    if (najdeny != nullptr) {
        // Vypíšeme obsah nájdeného prvku
        cout << "Nájdený študent:" << endl;
        cout << "  Meno: " << najdeny->obsah.meno << endl;
        cout << "  Priezvisko: " << najdeny->obsah.priezvisko << endl;
        cout << "  Imatrikulačné číslo: " << najdeny->obsah.imatrikulacneCislo << endl;
    } else {
        // Ak sme nenašli prvok, vypíšeme správu
        cout << "Prvok s imatrikulačným číslom '" << imatrikulacneCislo << "' sa nenašiel." << endl;
    }
}

// Funkcia pre zadaní "4" - výpis celého zoznamu
void vypisCelyZoznam() {
    if (zaciatok == nullptr) {
        cout << "Zoznam je prázdny." << endl;
        return;
    }
    
    PrvokZoznamu* aktualny = zaciatok;
    int poradie = 1;
    
    cout << "=== Celý zoznam študentov ===" << endl;
    
    // Prechádzame celým zoznamom a vypisujeme každý prvok
    while (aktualny != nullptr) {
        cout << poradie << ". Študent:" << endl;
        cout << "   Meno: " << aktualny->obsah.meno << endl;
        cout << "   Priezvisko: " << aktualny->obsah.priezvisko << endl;
        cout << "   Imatrikulačné číslo: " << aktualny->obsah.imatrikulacneCislo << endl;
        cout << endl;
        
        aktualny = aktualny->dalsi;
        poradie++;
    }
}

// Funkcia pre zadaní "5" - odstránenie študenta
void odstranStudenta() {
    string imatrikulacneCislo;
    
    cout << "Zadajte imatrikulačné číslo: ";
    cin >> imatrikulacneCislo;
    
    // Vyhľadáme prvok s daným imatrikulačným číslom
    PrvokZoznamu* odstranovany = najdiPodlaImatrikulacnehoCisla(imatrikulacneCislo);
    
    if (odstranovany == nullptr) {
        cout << "Prvok s imatrikulačným číslom '" << imatrikulacneCislo << "' sa nenašiel." << endl;
        return;
    }
    
    // Upravíme ukazovatele - predchádzajúci prvok bude ukazovať na nasledujúci (preskočíme odstraňovaný prvok)
    if (odstranovany->predchadzajuci != nullptr) {
        // Ak má predchádzajúci prvok, upravíme jeho dalsi ukazovateľ
        odstranovany->predchadzajuci->dalsi = odstranovany->dalsi;
    } else {
        // Ak je to prvý prvok, aktualizujeme zaciatok
        zaciatok = odstranovany->dalsi;
    }
    
    if (odstranovany->dalsi != nullptr) {
        // Ak má nasledujúci prvok, upravíme jeho predchadzajuci ukazovateľ
        odstranovany->dalsi->predchadzajuci = odstranovany->predchadzajuci;
    }
    
    // Uvoľníme pamäť
    delete odstranovany;
    
    cout << "Študent s imatrikulačným číslom '" << imatrikulacneCislo << "' bol odstránený." << endl;
}

int main() {
    string volba;
    
    cout << "=== Program pre správu zreťazeného zoznamu študentov ===" << endl;
    cout << "1 - Pridať/aktualizovať študenta" << endl;
    cout << "2 - Vyhľadať podľa priezviska" << endl;
    cout << "3 - Vyhľadať podľa imatrikulačného čísla" << endl;
    cout << "4 - Vypísať celý zoznam" << endl;
    cout << "5 - Odstrániť študenta" << endl;
    cout << "0 - Ukončiť program" << endl;
    
    while (true) {
        cout << "\nZadajte voľbu: ";
        cin >> volba;
        
        if (volba == "1") {
            pridajAleboAktualizujStudenta();
        } else if (volba == "2") {
            vyhladajPodlaPriezviska();
        } else if (volba == "3") {
            vyhladajPodlaImatrikulacnehoCisla();
        } else if (volba == "4") {
            vypisCelyZoznam();
        } else if (volba == "5") {
            odstranStudenta();
        } else if (volba == "0") {
            break;
        } else {
            cout << "Neplatná voľba. Skúste znova." << endl;
        }
    }
    
    // Uvoľníme pamäť pred ukončením programu
    PrvokZoznamu* aktualny = zaciatok;
    while (aktualny != nullptr) {
        PrvokZoznamu* dalsi = aktualny->dalsi;
        delete aktualny;
        aktualny = dalsi;
    }
    
    return 0;
}

