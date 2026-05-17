#include <iostream>
#include <vector>
#include <map>
using namespace std;

// Disease class
class Disease {
public:
    string name;
    vector<string> symptoms;
    string advice;
    string doctor;

    Disease(string n,
            vector<string> s,
            string a,
            string d) {

        name = n;
        symptoms = s;
        advice = a;
        doctor = d;
    }
};

// Store answers
map<string, bool> symptomAnswers;

// Function to ask symptoms
void askSymptom(string symptom) {

    string ans;

    cout << "Do you have " << symptom
         << "? (yes/no): ";

    cin >> ans;

    if (ans == "yes") {
        symptomAnswers[symptom] = true;
    }
    else {
        symptomAnswers[symptom] = false;
    }
}

int main() {

    cout << "===== SIMPLE MEDICAL EXPERT SYSTEM =====\n";

    string patient;

    cout << "\nEnter Patient Name: ";
    cin.ignore();
    getline(cin, patient);

    // Disease Database
    vector<Disease> diseases = {

        Disease(
            "Common Cold",
            {"runny nose", "sneezing",
             "sore throat", "mild cough"},
            "Take rest and drink warm fluids.",
            "General Physician"
        ),

        Disease(
            "Influenza",
            {"high fever", "body pain",
             "fatigue", "dry cough"},
            "Take paracetamol and proper bed rest.",
            "General Physician"
        ),

        Disease(
            "Migraine",
            {"severe headache",
             "sensitivity to light",
             "nausea"},
            "Rest in a dark quiet room.",
            "Neurologist"
        ),

        Disease(
            "Diabetes",
            {"frequent urination",
             "excessive thirst",
             "fatigue"},
            "Check blood sugar regularly.",
            "Endocrinologist"
        ),

        Disease(
            "Dengue",
            {"high fever",
             "joint pain",
             "skin rash"},
            "Drink plenty of fluids and consult doctor immediately.",
            "Infectious Disease Specialist"
        )
    };

    // Ask symptoms
    askSymptom("runny nose");
    askSymptom("sneezing");
    askSymptom("sore throat");
    askSymptom("mild cough");
    askSymptom("high fever");
    askSymptom("body pain");
    askSymptom("fatigue");
    askSymptom("dry cough");
    askSymptom("severe headache");
    askSymptom("sensitivity to light");
    askSymptom("nausea");
    askSymptom("frequent urination");
    askSymptom("excessive thirst");
    askSymptom("joint pain");
    askSymptom("skin rash");

    // Store confirmed symptoms
    vector<string> confirmedSymptoms;

    for (auto s : symptomAnswers) {

        if (s.second == true) {

            confirmedSymptoms.push_back(s.first);
        }
    }

    // Disease matching
    int maxMatch = 0;
    Disease* bestDisease = NULL;

    for (int i = 0; i < diseases.size(); i++) {

        int matchCount = 0;

        for (int j = 0;
             j < diseases[i].symptoms.size();
             j++) {

            string diseaseSymptom =
                    diseases[i].symptoms[j];

            for (int k = 0;
                 k < confirmedSymptoms.size();
                 k++) {

                if (diseaseSymptom ==
                    confirmedSymptoms[k]) {

                    matchCount++;
                }
            }
        }

        if (matchCount > maxMatch) {

            maxMatch = matchCount;
            bestDisease = &diseases[i];
        }
    }

    // Final Report
    cout << "\n===== DIAGNOSIS REPORT =====\n";

    cout << "Patient Name : "
         << patient << endl;

    cout << "\nSymptoms Confirmed:\n";

    for (string s : confirmedSymptoms) {

        cout << "- " << s << endl;
    }

    if (bestDisease != NULL) {

        cout << "\nPossible Disease : "
             << bestDisease->name << endl;

        cout << "Recommended Doctor : "
             << bestDisease->doctor << endl;

        cout << "Advice : "
             << bestDisease->advice << endl;
    }

    else {

        cout << "\nNo disease matched.\n";
    }

    return 0;
}