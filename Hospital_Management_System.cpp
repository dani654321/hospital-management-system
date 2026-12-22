#include <iostream>  
#include <limits>     // Provides stream-size limits used to clear input buffers.
#include <cctype>     // Provides character classification and conversion functions.
#include <stdexcept>  // Provides the runtime_error exception used for input failures.
#include <string>
#include <fstream>
#include <sstream>    
#include <filesystem>
using namespace std;

string dataFilePath(const string& filename)
{
    namespace fs = std::filesystem;
    try
    {
        fs::path directory = fs::current_path();
        fs::path nearestDataDirectory;
        while(true)
        {
            if(fs::exists(directory / "Hospital_Management_System.cpp") ||
               fs::exists(directory / "Hospital Management System.cpp") ||
               fs::exists(directory / "Hospital Management System GUI.py"))
                return (directory / filename).string();

            if(nearestDataDirectory.empty() &&
               (fs::exists(directory / "appointments.csv") ||
                fs::exists(directory / "admissions.csv")))
                nearestDataDirectory = directory;

            const fs::path parent = directory.parent_path();
            if(parent == directory) break;
            directory = parent;
        }
        if(!nearestDataDirectory.empty())
            return (nearestDataDirectory / filename).string();
        return (fs::current_path() / filename).string();
    }
    catch(const fs::filesystem_error& error)
    {
        throw runtime_error(string("Unable to locate hospital data files: ") + error.what());
    }
}

// Reads and validates the patient's gender.
// M or m means male; F or f means female.
char gender()
{
    char g;

    while(true)
    {
        cout << "Enter gender (M/F): ";

        // A false return means that input has reached end-of-file or failed.
        if(!(cin >> g))
        {
            return '\0';
        }

        if(g == 'M' || g == 'm')
        {
            cout << "Male" << endl;
            return g;
        }
        else if(g == 'F' || g == 'f')
        {
            cout << "Female" << endl;
            return g;
        }
        else
        {
            cout << "Invalid input. Try again." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Reads a non-empty patient name using the full input line.
string name()
{
  string n;
  while(true)
  {
    cout << "Enter name: ";
    if(!getline(cin, n))
    {
      throw runtime_error("Unable to read patient name.");
    }
    // Reject whitespace-only names.
    if(n.find_first_not_of(" \t\r\n") != string::npos)
    {
      return n;
    }
    cout << "Name cannot be empty. Try again.\n";
  }
}

// Reads an age containing digits only.
string age()
{
  string a;
  while(true)
  {
    cout << "Enter age: ";
    if(!(cin >> a))
    {
      throw runtime_error("Unable to read patient age.");
    }
    bool valid = true;
    for(unsigned char character : a)
    {
      // isdigit is checked with an unsigned character to avoid ctype errors.
      if(!isdigit(character))
      {
        valid = false;
        break;
      }
    }
    if(valid)
    {
      return a;
    }
    cout << "Age must contain digits only. Try again.\n";
  }
}

// Reads a contact number containing at least one digit and common separators.
string mobile()
{
  string m;
  while(true)
  {
    cout << "Enter mobile number: ";
    if(!getline(cin, m))
    {
      throw runtime_error("Unable to read mobile number.");
    }
    bool has_digit = false;
    bool valid = true;
    for(unsigned char character : m)
    {
      if(isdigit(character))
      {
        has_digit = true;
      }
      // Permit digits and separators commonly used in phone numbers.
      else if(character != '+' && character != '-' &&
              character != '(' && character != ')' && character != ' ')
      {
        valid = false;
        break;
      }
    }
    if(valid && has_digit)
    {
      return m;
    }
    cout << "Enter a phone number using digits and common separators. Try again.\n";
  }
}

// Forward declaration because get_choice uses case_sensitivity defined below.
string case_sensitivity(string input);

// Displays a heading and repeatedly validates a selection against an options array.
string get_choice(string options[], int size, string heading)
{
    string choice;

    while(true)
    {
        cout << heading << endl;
        for(int i = 0; i < size; i++)
        {
            cout << i + 1 << ". " << options[i] << endl;
        }
        cout << "Enter your choice: ";
        if(!getline(cin >> ws, choice))
        {
            throw runtime_error("Input ended while waiting for a selection.");
        }

        // Compare both strings in lowercase so choices are case-insensitive.
        for(int i = 0; i < size; i++)
        {
            if(case_sensitivity(choice) == case_sensitivity(options[i]) ||
               choice == to_string(i + 1))
            {
                return options[i];
            }
        }

        cout << "Invalid choice! Try again.\n";
    }
}

// Converts a string to lowercase without changing the original variable at the call site.
string case_sensitivity(string input)
{
  for(char& character : input)
  {
    character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
  }
  return input;
}

// Prints each item in a department, doctor, day, or time-slot array.
void display_department_doctor(string arr[], int size)
{
    for(int i = 0; i < size; i++)
    {
        cout << arr[i] << endl;
    }
}

// Guides the user through department, doctor, day, and time-slot selection.
// The returned text is used by main() to print the final appointment summary.
bool isSlotBooked(const string& doctor, const string& day, const string& slot,
                   const string& service = "Checkup")
{
    ifstream file(dataFilePath("appointments.csv"));
    string line;
    getline(file, line);
    while(getline(file, line))
    {
        string fields[9];
        string field;
        stringstream row(line);
        int index = 0;
        while(index < 9 && getline(row, field, ','))
        {
            fields[index] = field;
            index++;
        }
        if(index == 9 && fields[4] == service && fields[6] == doctor &&
           fields[7] == day && fields[8] == slot)
            return true;
    }
    return false;
}

string chooseAvailableSlot(const string& doctor, const string& day,
                           string slots[], int size,
                           const string& service = "Checkup")
{
    bool booked[10] = {};
    cout << "\nTime slots for " << doctor << " on " << day << ":\n";
    for(int i = 0; i < size; i++)
    {
        booked[i] = isSlotBooked(doctor, day, slots[i], service);
        cout << i + 1 << ". " << slots[i]
             << (booked[i] ? " (Booked)" : " (Available)") << endl;
    }
    string choice;
    while(true)
    {
        cout << "Enter an available slot number: ";
        if(!getline(cin >> ws, choice))
            throw runtime_error("Input ended while waiting for a time slot.");
        bool matched = false;
        for(int i = 0; i < size; i++)
        {
            if(choice == to_string(i + 1) || choice == slots[i])
            {
                matched = true;
                if(booked[i]) cout << "That slot is booked. Please choose an available slot.\n";
                else return slots[i];
                break;
            }
        }
        if(!matched) cout << "Invalid choice. Enter one of the listed slot numbers.\n";
    }
}

string appointmentField(const string& details, const string& label)
{
    const size_t start = details.find(label);
    if(start == string::npos) return "";
    const size_t valueStart = start + label.length();
    const size_t end = details.find('\n', valueStart);
    return details.substr(valueStart, end == string::npos ? string::npos : end - valueStart);
}

void saveAppointment(const string& patientName, const string& ageValue,
                     const string& genderValue, const string& phone,
                     const string& service, const string& details)
{
    const string department = appointmentField(details, "Department: ");
    const string doctor = appointmentField(details, "Doctor: ");
    const string day = appointmentField(details, "Day: ");
    string timeSlot = appointmentField(details, "Slot: ");
    if(timeSlot.empty()) timeSlot = appointmentField(details, "Surgery Slot: ");
    if(department.empty() || doctor.empty() || day.empty() || timeSlot.empty())
        throw runtime_error("Could not read the selected appointment details.");
    if(isSlotBooked(doctor, day, timeSlot, service))
        throw runtime_error("That appointment slot has already been booked.");

    ifstream existingFile(dataFilePath("appointments.csv"));
    string firstLine;
    const bool needsHeader = !getline(existingFile, firstLine);
    existingFile.close();
    ofstream file(dataFilePath("appointments.csv"), ios::app);
    if(!file) throw runtime_error("Could not open appointments.csv for saving.");
    if(needsHeader)
        file << "PatientName,Age,Gender,Phone,Service,Department,Doctor,Day,TimeSlot\n";
    file << patientName << ',' << ageValue << ',' << genderValue << ',' << phone << ','
         << service << ',' << department << ',' << doctor << ',' << day << ','
         << timeSlot << '\n';
}
string appointment()
{
  // Top-level departments offered by the hospital.
  string departments[7] = {
    "General Medicine",
    "Cardiology",
    "Dermatology",
    "Orthopedics",
    "Neurology",
    "Pediatrics",
    "Gynecology"
  };
  string selected_day, selected_slot;
  string selected_doctor;
  string selected_department;
  string choice_department;

  // Present all departments, then normalize the selected department for matching.
  cout << "Available Departments:\n";
  display_department_doctor(departments, 7);
  choice_department = get_choice(departments, 7, "Select a department:");
  selected_department = choice_department;
  choice_department = case_sensitivity(choice_department);

  // General Medicine: choose a listed doctor, weekday, and available slot.
  if(choice_department == "general medicine")
  {
    cout << "You have selected General Medicine." << endl;
    string available_doctors[5] = {
    "Dr. Asghar",
    "Dr. Bilal",
    "Dr. Khan",
    "Dr. Ahmed",
    "Dr. Ali"
    };
    cout << "Available Doctors:" << endl;
    display_department_doctor(available_doctors, 5);
    string choice_doctor;
    choice_doctor = get_choice(available_doctors, 5, "Select a doctor:");
    selected_doctor = choice_doctor;
    choice_doctor = case_sensitivity(choice_doctor);
    if(choice_doctor == "dr. asghar")
    {
      cout << "You have selected Dr. Asghar." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "4:00 PM - 4:30 PM"
      };
      selected_day = get_choice(available_days, 5, "Select a day:");
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. bilal")
    {
      cout << "You have selected Dr. Bilal." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "1:00 PM - 1:30 PM",
        "2:00 PM - 2:30 PM",
        "5:00 PM - 5:30 PM",
        "7:00 PM - 7:30 PM"
      };
      selected_day = get_choice(available_days, 5, "Select a day:");
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. khan")
    {
      cout << "You have selected Dr. Khan." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "11:00 AM - 11:30 AM",
        "12:00 PM - 12:30 PM",
        "1:00 PM - 1:30 PM",
        "5:00 PM - 5:30 PM",
        "8:00 PM - 8:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. ahmed")
    {
      cout << "You have selected Dr. Ahmed." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "11:00 AM - 11:30 AM",
        "1:00 PM - 1:30 PM",
        "4:00 PM - 4:30 PM",
        "8:00 PM - 8:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. ali")
    {
      cout << "You have selected Dr. Ali." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "12:00 PM - 12:30 PM",
        "8:00 PM - 8:30 PM",
        "9:00 PM - 9:30 PM",
        "10:00 PM - 10:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else
    {
      cout<<"Invalid input";
      return "";
    }
  }
  // Cardiology: choose a listed doctor, weekday, and available slot.
  else if(choice_department == "cardiology")
  {
    cout << "You have selected Cardiology." << endl;
    string available_doctors[5] = {
    "Dr. Huzaifa",
    "Dr. Basit",
    "Dr. Sana",
    "Dr. Ahmer",
    "Dr. Zainab"
    };
    string choice_doctor;
    cout << "Available Doctors:" << endl;
    display_department_doctor(available_doctors, 5);
    choice_doctor = get_choice(available_doctors, 5, "Select a doctor:");
    selected_doctor = choice_doctor;
    choice_doctor = case_sensitivity(choice_doctor);
    if(choice_doctor == "dr. huzaifa")
    {
      cout << "You have selected Dr. Huzaifa." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "4:00 PM - 4:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. basit")
    {
      cout << "You have selected Dr. Basit." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "4:00 PM - 4:30 PM",
        "8:00 PM - 8:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. sana")
    {
      cout << "You have selected Dr. Sana." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "5:00 PM - 5:30 PM",
        "10:00 PM - 10:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. ahmer")
    {
      cout << "You have selected Dr. Ahmer." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "11:00 AM - 11:30 AM",
        "1:00 PM - 1:30 PM",
        "3:00 PM - 3:30 PM",
        "6:00 PM - 6:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. zainab")
    {
      cout << "You have selected Dr. Zainab." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };      
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "7:00 PM - 7:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else
    {
      cout << "Invalid input" << endl;
      return "";
    }
  }
  // Dermatology: choose a listed doctor, weekday, and available slot.
  else if(choice_department == "dermatology")
  {
    cout << "You have selected Dermatology." << endl;
    string available_doctors[5] = {
    "Dr. Ayesha",
    "Dr. Hina",
    "Dr. Sana",
    "Dr. Sarmad",
    "Dr. Zoya"
    };
    string choice_doctor;
    cout << "Available Doctors:" << endl;
    display_department_doctor(available_doctors, 5);
    choice_doctor = get_choice(available_doctors, 5, "Select a doctor:");
    selected_doctor = choice_doctor;
    choice_doctor = case_sensitivity(choice_doctor);
    if(choice_doctor == "dr. ayesha")
    {
      cout << "You have selected Dr. Ayesha." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "4:00 PM - 4:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. hina")
    {
      cout << "You have selected Dr. Hina." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "11:00 AM - 11:30 AM",
        "5:00 PM - 5:30 PM",
        "6:00 PM - 6:30 PM",
        "10:00 PM - 10:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. sana")
    {
      cout << "You have selected Dr. Sana." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "1:00 PM - 1:30 PM",
        "4:00 PM - 4:30 PM",
        "9:00 PM - 9:30 PM",
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. sarmad")
    {
      cout << "You have selected Dr. Sarmad." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "12:00 PM - 12:30 PM",
        "1:00 PM - 1:30 PM",
        "3:00 PM - 3:30 PM",
        "5:00 PM - 5:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. zoya")
    {
      cout << "You have selected Dr. Zoya." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "1:00 PM - 1:30 PM",
        "3:00 PM - 3:30 PM",
        "6:00 PM - 6:30 PM"
      };    
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else
    {
      cout << "Invalid input" << endl;
      return "";
    }
  }
  // Neurology: choose a listed doctor, weekday, and available slot.
  else if(choice_department == "neurology")
  {
    cout << "You have selected Neurology." << endl;
    string available_doctors[5] = {
    "Dr. Adeel",
    "Dr. Hummera",
    "Dr. Ehtisham",
    "Dr. Sarah",
    "Dr. Zain"
    };
    string choice_doctor;
    cout << "Available Doctors:" << endl;
    display_department_doctor(available_doctors, 5);
    choice_doctor = get_choice(available_doctors, 5, "Select a doctor:");
    selected_doctor = choice_doctor;
    choice_doctor = case_sensitivity(choice_doctor);
    if(choice_doctor == "dr. adeel")
    {
      cout << "You have selected Dr. Adeel." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. hummera")
    {
      cout << "You have selected Dr. Hummera." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "6:00 PM - 6:30 PM",
        "7:00 PM - 7:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. ehtisham")
    {
      cout << "You have selected Dr. Ehtisham." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "10:00 AM - 10:30 AM",
        "12:00 PM - 12:30 PM",
        "9:00 PM - 9:30 PM",
        "10:00 PM - 10:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. sarah")
    {
      cout << "You have selected Dr. Sarah." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "11:00 AM - 11:30 AM",
        "1:00 PM - 1:30 PM",
        "5:00 PM - 5:30 PM",
        "7:00 PM - 7:30 PM",
        "10:00 PM - 10:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. zain")
    {
      cout << "You have selected Dr. Zain." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "5:00 PM - 5:30 PM",
        "6:00 PM - 6:30 PM",
        "7:00 PM - 7:30 PM",
        "8:00 PM - 8:30 PM",
        "9:00 PM - 9:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else
    {
      cout << "Invalid input" << endl;
      return "";
    }
  }
  // Orthopedics: choose a listed doctor, weekday, and available slot.
  else if(choice_department == "orthopedics")
  {
    cout << "You have selected Orthopedics." << endl;
    string available_doctors[5] = {
    "Dr. Subhan",
    "Dr. Tariq",
    "Dr. Faizan",
    "Dr. Hamza",
    "Dr. Areeba"
    };
    string choice_doctor;
    cout << "Available Doctors:" << endl;
    display_department_doctor(available_doctors, 5);
    choice_doctor = get_choice(available_doctors, 5, "Select a doctor:");
    selected_doctor = choice_doctor;
    choice_doctor = case_sensitivity(choice_doctor);
    if(choice_doctor == "dr. subhan")
    {
      cout << "You have selected Dr. Subhan." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "7:00 PM - 7:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. tariq")
    {
      cout << "You have selected Dr. Tariq." << endl;
       string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "11:00 AM - 11:30 AM",
        "3:00 PM - 3:30 PM",
        "4:00 PM - 4:30 PM",
        "6:00 PM - 6:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. faizan")
    {
      cout << "You have selected Dr. Faizan." << endl;
       string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };      
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "12:00 PM - 12:30 PM",
        "2:00 PM - 2:30 PM",
        "5:00 PM - 5:30 PM",
        "8:00 PM - 8:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. hamza")
    {
      cout << "You have selected Dr. Hamza." << endl;
       string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "7:00 PM - 7:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. areeba")
    {
      cout << "You have selected Dr. Areeba." << endl;
       string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "7:00 PM - 7:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else
    {
      cout << "Invalid input" << endl;
      return "";
    }
  }
  // Pediatrics: choose a listed doctor, weekday, and available slot.
  else if(choice_department == "pediatrics")
  {
    cout << "You have selected Pediatrics." << endl;
    string available_doctors[5] = {
      "Dr. Hassan",
      "Dr. Hafeez",
      "Dr. Babar",
      "Dr. Naseem",
      "Dr. Sadia"
    };
    string choice_doctor;
    cout << "Available Doctors:" << endl;
    display_department_doctor(available_doctors, 5);
    choice_doctor = get_choice(available_doctors, 5, "Select a doctor:");
    selected_doctor = choice_doctor;
    choice_doctor = case_sensitivity(choice_doctor);
    if(choice_doctor == "dr. hassan")
    {
      cout << "You have selected Dr. Hassan." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "7:00 PM - 7:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. hafeez")
    {
      cout << "You have selected Dr. Hafeez." << endl;
      string available_days[5]={
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "11:00 AM - 11:30 AM",
        "12:00 PM - 12:30 PM",
        "4:00 PM - 4:30 PM",
        "8:00 PM - 8:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. babar")
    {
      cout << "You have selected Dr. Babar." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "10:00 AM - 10:30 AM",
        "1:00 PM - 1:30 PM",
        "5:00 PM - 5:30 PM",
        "6:00 PM - 6:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. naseem")
    {
      cout << "You have selected Dr. Naseem." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "11:00 AM - 11:30 AM",
        "5:00 PM - 5:30 PM",
        "9:00 PM - 9:30 PM",
        "10:00 PM - 10:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. sadia")
    {
      cout << "You have selected Dr. Sadia." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "5:00 PM - 5:30 PM",
        "6:00 PM - 6:30 PM",
        "7:00 PM - 7:30 PM",
        "8:00 PM - 8:30 PM",
        "10:00 PM - 10:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else
    {
      cout << "Invalid input" << endl;
      return "";
    }
  }
  // Gynecology: choose a listed doctor, weekday, and available slot.
  else if(choice_department == "gynecology")
  {
    cout << "You have selected Gynecology." << endl;
    string available_doctors[5] = {
      "Dr. Hafsa",
      "Dr. Minahil",
      "Dr. Emaan",
      "Dr. Rabia",
      "Dr. Rameen"
    };
    string choice_doctor;
    cout << "Available Doctors:" << endl;
    display_department_doctor(available_doctors, 5);
    choice_doctor = get_choice(available_doctors, 5, "Select a doctor:");
    selected_doctor = choice_doctor;
    choice_doctor = case_sensitivity(choice_doctor);
    if(choice_doctor == "dr. hafsa")
    {
      cout << "You have selected Dr. Hafsa." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "10:00 AM - 10:30 AM",
        "11:00 AM - 11:30 AM",
        "2:00 PM - 2:30 PM",
        "3:00 PM - 3:30 PM",
        "7:00 PM - 7:30 PM"
      };
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. minahil")
    {
        cout << "You have selected Dr. Minahil." << endl;
        string available_days[5] = {
          "Monday",
          "Tuesday",
          "Wednesday",
          "Thursday",
          "Friday"
        };
        cout << "Available Days:" << endl;
        display_department_doctor(available_days, 5);
        selected_day = get_choice(available_days, 5, "Select a day:");
        string available_slots[5] = {
          "9:00 AM - 9:30 AM",
          "11:00 AM - 11:30 AM",
          "1:00 PM - 1:30 PM",
          "4:00 PM - 4:30 PM",
          "8:00 PM - 8:30 PM"
        }; 
        selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
        cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. emaan")
    {
      cout << "You have selected Dr. Emaan." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "9:00 AM - 9:30 AM",
        "11:00 AM - 11:30 AM",
        "3:00 PM - 3:30 PM",
        "5:00 PM - 5:30 PM",
        "8:00 PM - 8:30 PM"
      };   
    selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
    cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. rabia")
    {
    cout << "You have selected Dr. Rabia." << endl;
    string available_days[5] = {
      "Monday",
      "Tuesday",
      "Wednesday",
      "Thursday",
      "Friday"
    };
    cout << "Available Days:" << endl;
    display_department_doctor(available_days, 5);
    selected_day = get_choice(available_days, 5, "Select a day:");
    string available_slots[5] = {
      "11:00 AM - 11:30 AM",
      "12:00 PM - 12:30 PM",
      "3:00 PM - 3:30 PM",
      "6:00 PM - 6:30 PM",
      "9:00 PM - 9:30 PM"
    };
    selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
    cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
    else if(choice_doctor == "dr. rameen")
    {
      cout << "You have selected Dr. Rameen." << endl;
      string available_days[5] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
      };
      cout << "Available Days:" << endl;
      display_department_doctor(available_days, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      string available_slots[5] = {
        "6:00 PM - 6:30 PM",
        "7:00 PM - 7:30 PM",
        "8:00 PM - 8:30 PM",
        "9:00 PM - 9:30 PM",
        "10:00 PM - 10:30 PM"
      };    
      selected_slot = chooseAvailableSlot(selected_doctor, selected_day, available_slots, 5);
      cout << "You have selected " << selected_day << " at " << selected_slot << "." << endl;
    }
  }  
  else
  {
    cout << "Invalid input" << endl;
    return "";
  }

  // Format the successful selections as a summary that main() can print.
 return "Department: " + selected_department +
       "\nDoctor: " + selected_doctor +
       "\nDay: " + selected_day +
       "\nSlot: " + selected_slot;
}

// Books a surgery for one of the hospital departments on a weekday and time slot.
string surgery_appointment()
{
  string departments[7] = {
    "General Medicine", "Cardiology", "Dermatology", "Orthopedics",
    "Neurology", "Pediatrics", "Gynecology"
  };
  string available_days[5] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
  string surgery_doctors[7] = {
    "Dr. Asghar", "Dr. Huzaifa", "Dr. Ayesha", "Dr. Adeel",
    "Dr. Subhan", "Dr. Hassan", "Dr. Hafsa"
  };
  string surgery_slots[7][3] = {
    {"7:00 AM - 7:30 AM", "11:00 PM - 11:30 PM", ""},
    {"7:00 AM - 7:30 AM", "8:00 AM - 8:30 AM", "11:00 PM - 11:30 PM"},
    {"8:00 AM - 8:30 AM", "11:00 PM - 11:30 PM", ""},
    {"7:00 AM - 7:30 AM", "", ""},
    {"8:00 AM - 8:30 AM", "11:00 PM - 11:30 PM", ""},
    {"7:00 AM - 7:30 AM", "8:00 AM - 8:30 AM", ""},
    {"11:00 PM - 11:30 PM", "", ""}
  };
  int surgery_slot_counts[7] = {2, 3, 2, 1, 2, 2, 1};

  cout << "Available Departments for Surgery:\n";
  string selected_department = get_choice(departments, 7, "Select a surgery department:");
  int departmentIndex = 0;
  while(departments[departmentIndex] != selected_department) departmentIndex++;
  string doctorOptions[1] = {surgery_doctors[departmentIndex]};
  string selected_doctor = get_choice(doctorOptions, 1, "Select a surgery doctor:");
  string selected_day = get_choice(available_days, 5, "Select a surgery day:");
  string selected_slot = chooseAvailableSlot(selected_doctor, selected_day,
      surgery_slots[departmentIndex], surgery_slot_counts[departmentIndex], "Surgery");

  return "Department: " + selected_department +
         "\nDoctor: " + selected_doctor +
         "\nDay: " + selected_day +
         "\nSurgery Slot: " + selected_slot;
}
const int DEPARTMENT_COUNT = 7;
const int GENERAL_BEDS_PER_WARD = 10;
const int PRIVATE_ROOMS_PER_DEPARTMENT = 4;
const int EMERGENCY_WARD_COUNT = 2;
const int EMERGENCY_BEDS_PER_WARD = 7;
const int TOTAL_PATIENT_BEDS =
    DEPARTMENT_COUNT * (GENERAL_BEDS_PER_WARD + PRIVATE_ROOMS_PER_DEPARTMENT) +
    EMERGENCY_WARD_COUNT * EMERGENCY_BEDS_PER_WARD;

struct HospitalFacilities
{
    int generalWardOccupancy[DEPARTMENT_COUNT];
    int privateRoomOccupancy[DEPARTMENT_COUNT];
    int emergencyWardOccupancy[EMERGENCY_WARD_COUNT];
    string generalWardPatients[DEPARTMENT_COUNT][GENERAL_BEDS_PER_WARD];
    string privateRoomPatients[DEPARTMENT_COUNT][PRIVATE_ROOMS_PER_DEPARTMENT];
    string emergencyWardPatients[EMERGENCY_WARD_COUNT][EMERGENCY_BEDS_PER_WARD];
    string generalWardPhones[DEPARTMENT_COUNT][GENERAL_BEDS_PER_WARD];
    string privateRoomPhones[DEPARTMENT_COUNT][PRIVATE_ROOMS_PER_DEPARTMENT];
    string emergencyWardPhones[EMERGENCY_WARD_COUNT][EMERGENCY_BEDS_PER_WARD];
};

string facilityDepartments[DEPARTMENT_COUNT] = {
    "General Medicine",
    "Cardiology",
    "Dermatology",
    "Orthopedics",
    "Neurology",
    "Pediatrics",
    "Gynecology"
};

// Show bed capacity and the doctor consultation room assigned to each department.
int findFacilityDepartment(const string& department)
{
    for(int i = 0; i < DEPARTMENT_COUNT; i++)
        if(facilityDepartments[i] == department) return i;
    return -1;
}

bool phoneAlreadyAdmitted(const HospitalFacilities& facilities, const string& phone)
{
    for(int department = 0; department < DEPARTMENT_COUNT; department++)
    {
        for(int bed = 0; bed < GENERAL_BEDS_PER_WARD; bed++)
            if(facilities.generalWardPhones[department][bed] == phone) return true;
        for(int room = 0; room < PRIVATE_ROOMS_PER_DEPARTMENT; room++)
            if(facilities.privateRoomPhones[department][room] == phone) return true;
    }
    for(int ward = 0; ward < EMERGENCY_WARD_COUNT; ward++)
        for(int bed = 0; bed < EMERGENCY_BEDS_PER_WARD; bed++)
            if(facilities.emergencyWardPhones[ward][bed] == phone) return true;
    return false;
}

void saveAdmission(const string& patientName, const string& ageValue,
                   const string& genderValue, const string& phone,
                   const string& patientType, const string& department,
                   const string& ward, int spaceNumber)
{
    ifstream existingFile(dataFilePath("admissions.csv"));
    string firstLine;
    const bool needsHeader = !getline(existingFile, firstLine);
    existingFile.close();
    ofstream file(dataFilePath("admissions.csv"), ios::app);
    if(!file) throw runtime_error("Could not open admissions.csv for saving.");
    if(needsHeader)
        file << "Name,Age,Gender,Phone,AdmissionType,Department,WardOrRoom,SpaceNumber\n";
    file << patientName << ',' << ageValue << ',' << genderValue << ',' << phone << ','
         << patientType << ',' << department << ',' << ward << ',' << spaceNumber << '\n';
}

void loadAdmissions(HospitalFacilities& facilities)
{
    ifstream file(dataFilePath("admissions.csv"));
    string line;
    getline(file, line);
    while(getline(file, line))
    {
        string fields[8];
        string field;
        stringstream row(line);
        int count = 0;
        while(count < 8 && getline(row, field, ','))
        {
            fields[count] = field;
            count++;
        }
        if(count != 8) continue;
        int spaceNumber = 0;
        stringstream numberInput(fields[7]);
        numberInput >> spaceNumber;
        const int department = findFacilityDepartment(fields[5]);

        if(fields[4] == "General Ward" && department >= 0 &&
           spaceNumber >= 1 && spaceNumber <= GENERAL_BEDS_PER_WARD &&
           facilities.generalWardPatients[department][spaceNumber - 1].empty())
        {
            facilities.generalWardPatients[department][spaceNumber - 1] = fields[0];
            facilities.generalWardPhones[department][spaceNumber - 1] = fields[3];
            facilities.generalWardOccupancy[department]++;
        }
        else if(fields[4] == "Private Patient Room" && department >= 0 &&
                spaceNumber >= 1 && spaceNumber <= PRIVATE_ROOMS_PER_DEPARTMENT &&
                facilities.privateRoomPatients[department][spaceNumber - 1].empty())
        {
            facilities.privateRoomPatients[department][spaceNumber - 1] = fields[0];
            facilities.privateRoomPhones[department][spaceNumber - 1] = fields[3];
            facilities.privateRoomOccupancy[department]++;
        }
        else if(fields[4] == "Emergency Ward")
        {
            const int ward = fields[6] == "Emergency Ward 1" ? 0 :
                             fields[6] == "Emergency Ward 2" ? 1 : -1;
            if(ward >= 0 && spaceNumber >= 1 && spaceNumber <= EMERGENCY_BEDS_PER_WARD &&
               facilities.emergencyWardPatients[ward][spaceNumber - 1].empty())
            {
                facilities.emergencyWardPatients[ward][spaceNumber - 1] = fields[0];
                facilities.emergencyWardPhones[ward][spaceNumber - 1] = fields[3];
                facilities.emergencyWardOccupancy[ward]++;
            }
        }
    }
}

void removeAdmission(const string& phone)
{
    ifstream inputFile(dataFilePath("admissions.csv"));
    string line;
    string rows[TOTAL_PATIENT_BEDS];
    int keptRows = 0;
    getline(inputFile, line); // Skip the old header.
    while(getline(inputFile, line))
    {
        string fields[8];
        string field;
        stringstream row(line);
        int count = 0;
        while(count < 8 && getline(row, field, ','))
        {
            fields[count] = field;
            count++;
        }
        if(count == 8 && fields[3] != phone && keptRows < TOTAL_PATIENT_BEDS)
        {
            rows[keptRows] = line;
            keptRows++;
        }
    }
    inputFile.close();
    ofstream outputFile(dataFilePath("admissions.csv"));
    if(!outputFile) throw runtime_error("Could not open admissions.csv to update it.");
    outputFile << "Name,Age,Gender,Phone,AdmissionType,Department,WardOrRoom,SpaceNumber\n";
    for(int i = 0; i < keptRows; i++) outputFile << rows[i] << '\n';
}
void displayFacilityAvailability(const HospitalFacilities& facilities)
{
    string availabilityOptions[DEPARTMENT_COUNT + 1];
    for(int department = 0; department < DEPARTMENT_COUNT; department++)
        availabilityOptions[department] = facilityDepartments[department];
    availabilityOptions[DEPARTMENT_COUNT] = "All departments and emergency wards";
    const string selected = get_choice(availabilityOptions, DEPARTMENT_COUNT + 1,
        "Select a department to view, or choose the overall view:");

    cout << "\n================ WARD AND ROOM AVAILABILITY ================\n";
    if(selected == availabilityOptions[DEPARTMENT_COUNT])
    {
        int totalOccupied = 0;
        for(int department = 0; department < DEPARTMENT_COUNT; department++)
        {
            const int generalAvailable = GENERAL_BEDS_PER_WARD - facilities.generalWardOccupancy[department];
            const int privateAvailable = PRIVATE_ROOMS_PER_DEPARTMENT - facilities.privateRoomOccupancy[department];
            totalOccupied += facilities.generalWardOccupancy[department] + facilities.privateRoomOccupancy[department];
            cout << facilityDepartments[department] << ":\n"
                 << "  General Ward: " << generalAvailable << "/" << GENERAL_BEDS_PER_WARD << " beds available\n"
                 << "  Private Patient Rooms: " << privateAvailable << "/" << PRIVATE_ROOMS_PER_DEPARTMENT << " rooms available\n"
                 << "  Doctor Consultation Room: Room " << department + 1 << " (separate; not a patient bed)\n";
        }
        cout << "Emergency Ward 1: " << EMERGENCY_BEDS_PER_WARD - facilities.emergencyWardOccupancy[0] << "/" << EMERGENCY_BEDS_PER_WARD << " beds available\n"
             << "Emergency Ward 2: " << EMERGENCY_BEDS_PER_WARD - facilities.emergencyWardOccupancy[1] << "/" << EMERGENCY_BEDS_PER_WARD << " beds available\n";
        totalOccupied += facilities.emergencyWardOccupancy[0] + facilities.emergencyWardOccupancy[1];
        cout << "Total patient beds: " << TOTAL_PATIENT_BEDS << " | Occupied: " << totalOccupied
             << " | Available: " << TOTAL_PATIENT_BEDS - totalOccupied << "\n";
    }
    else
    {
        int departmentIndex = 0;
        while(facilityDepartments[departmentIndex] != selected) departmentIndex++;
        const int generalOccupied = facilities.generalWardOccupancy[departmentIndex];
        const int privateOccupied = facilities.privateRoomOccupancy[departmentIndex];
        cout << selected << ":\n"
             << "  General Ward: " << GENERAL_BEDS_PER_WARD - generalOccupied << "/" << GENERAL_BEDS_PER_WARD << " beds available (" << generalOccupied << " occupied)\n"
             << "  Private Patient Rooms: " << PRIVATE_ROOMS_PER_DEPARTMENT - privateOccupied << "/" << PRIVATE_ROOMS_PER_DEPARTMENT << " rooms available (" << privateOccupied << " occupied)\n"
             << "  Doctor Consultation Room: Room " << departmentIndex + 1 << " (separate; not a patient bed)\n";
    }
    cout << "============================================================\n";
}
void admitPatient(HospitalFacilities& facilities)
{
    string patientTypes[3] = {"General Ward", "Private Patient Room", "Emergency Ward"};
    const string patientType = get_choice(patientTypes, 3, "Choose a patient admission type:");
    const char genderValue = gender();
    if(genderValue == '\0') throw runtime_error("Input ended while reading gender.");
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    const string ageValue = age();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    const string patientName = name();
    const string phone = mobile();
    if(phoneAlreadyAdmitted(facilities, phone))
    {
        cout << "This phone number already has an active admission.\n";
        return;
    }
    const string genderText = (genderValue == 'M' || genderValue == 'm') ? "Male" : "Female";

    if(patientType == "General Ward")
    {
        const string department = get_choice(facilityDepartments, DEPARTMENT_COUNT, "Select a department:");
        const int departmentIndex = findFacilityDepartment(department);
        if(facilities.generalWardOccupancy[departmentIndex] >= GENERAL_BEDS_PER_WARD)
        {
            cout << "No general ward beds are available in " << department << ".\n";
            return;
        }
        for(int bed = 0; bed < GENERAL_BEDS_PER_WARD; bed++)
        {
            if(facilities.generalWardPatients[departmentIndex][bed].empty())
            {
                facilities.generalWardPatients[departmentIndex][bed] = patientName;
                facilities.generalWardPhones[departmentIndex][bed] = phone;
                facilities.generalWardOccupancy[departmentIndex]++;
                saveAdmission(patientName, ageValue, genderText, phone, patientType, department, "General Ward", bed + 1);
                cout << patientName << " assigned to " << department << " General Ward, bed " << bed + 1 << ".\n";
                return;
            }
        }
    }
    else if(patientType == "Private Patient Room")
    {
        const string department = get_choice(facilityDepartments, DEPARTMENT_COUNT, "Select a department:");
        const int departmentIndex = findFacilityDepartment(department);
        if(facilities.privateRoomOccupancy[departmentIndex] >= PRIVATE_ROOMS_PER_DEPARTMENT)
        {
            cout << "No private patient rooms are available in " << department << ".\n";
            return;
        }
        for(int room = 0; room < PRIVATE_ROOMS_PER_DEPARTMENT; room++)
        {
            if(facilities.privateRoomPatients[departmentIndex][room].empty())
            {
                facilities.privateRoomPatients[departmentIndex][room] = patientName;
                facilities.privateRoomPhones[departmentIndex][room] = phone;
                facilities.privateRoomOccupancy[departmentIndex]++;
                saveAdmission(patientName, ageValue, genderText, phone, patientType, department, "Private Patient Room", room + 1);
                cout << patientName << " assigned to " << department << " Private Patient Room " << room + 1 << ".\n";
                return;
            }
        }
    }
    else
    {
        string emergencyWards[EMERGENCY_WARD_COUNT] = {"Emergency Ward 1", "Emergency Ward 2"};
        const string selectedWard = get_choice(emergencyWards, EMERGENCY_WARD_COUNT, "Select an emergency ward:");
        const int wardIndex = selectedWard == emergencyWards[0] ? 0 : 1;
        if(facilities.emergencyWardOccupancy[wardIndex] >= EMERGENCY_BEDS_PER_WARD)
        {
            cout << "No beds are available in " << selectedWard << ".\n";
            return;
        }
        for(int bed = 0; bed < EMERGENCY_BEDS_PER_WARD; bed++)
        {
            if(facilities.emergencyWardPatients[wardIndex][bed].empty())
            {
                facilities.emergencyWardPatients[wardIndex][bed] = patientName;
                facilities.emergencyWardPhones[wardIndex][bed] = phone;
                facilities.emergencyWardOccupancy[wardIndex]++;
                saveAdmission(patientName, ageValue, genderText, phone, patientType, "", selectedWard, bed + 1);
                cout << patientName << " assigned to " << selectedWard << ", bed " << bed + 1 << ".\n";
                return;
            }
        }
    }
    throw runtime_error("Could not find an available bed or room.");
}

void dischargePatient(HospitalFacilities& facilities)
{
    cout << "Enter the phone number of the patient to discharge: ";
    string phone;
    if(!getline(cin >> ws, phone)) throw runtime_error("Unable to read patient phone number.");
    for(int department = 0; department < DEPARTMENT_COUNT; department++)
    {
        for(int bed = 0; bed < GENERAL_BEDS_PER_WARD; bed++)
        {
            if(facilities.generalWardPhones[department][bed] == phone)
            {
                const string patientName = facilities.generalWardPatients[department][bed];
                facilities.generalWardPatients[department][bed].clear();
                facilities.generalWardPhones[department][bed].clear();
                facilities.generalWardOccupancy[department]--;
                removeAdmission(phone);
                cout << patientName << " discharged from " << facilityDepartments[department] << " General Ward, bed " << bed + 1 << ".\n";
                return;
            }
        }
        for(int room = 0; room < PRIVATE_ROOMS_PER_DEPARTMENT; room++)
        {
            if(facilities.privateRoomPhones[department][room] == phone)
            {
                const string patientName = facilities.privateRoomPatients[department][room];
                facilities.privateRoomPatients[department][room].clear();
                facilities.privateRoomPhones[department][room].clear();
                facilities.privateRoomOccupancy[department]--;
                removeAdmission(phone);
                cout << patientName << " discharged from " << facilityDepartments[department] << " Private Patient Room " << room + 1 << ".\n";
                return;
            }
        }
    }
    for(int ward = 0; ward < EMERGENCY_WARD_COUNT; ward++)
    {
        for(int bed = 0; bed < EMERGENCY_BEDS_PER_WARD; bed++)
        {
            if(facilities.emergencyWardPhones[ward][bed] == phone)
            {
                const string patientName = facilities.emergencyWardPatients[ward][bed];
                facilities.emergencyWardPatients[ward][bed].clear();
                facilities.emergencyWardPhones[ward][bed].clear();
                facilities.emergencyWardOccupancy[ward]--;
                removeAdmission(phone);
                cout << patientName << " discharged from Emergency Ward " << ward + 1 << ", bed " << bed + 1 << ".\n";
                return;
            }
        }
    }
    cout << "No active admission was found for that phone number.\n";
}
void manageHospitalFacilities(HospitalFacilities& facilities)
{
    string options[4] = {
        "View bed and room availability",
        "Admit/assign patient",
        "Discharge patient",
        "Return to main menu"
    };

    while(true)
    {
        const string selection =
            get_choice(options, 4, "\nWard and room management:");
        if(selection == options[0])
        {
            displayFacilityAvailability(facilities);
        }
        else if(selection == options[1])
        {
            admitPatient(facilities);
        }
        else if(selection == options[2])
        {
            dischargePatient(facilities);
        }
        else
        {
            return;
        }
    }
}

void bookAppointment()
{
    char genderValue = gender();
    if(genderValue == '\0')
    {
        throw runtime_error("Input ended while reading gender.");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string ageValue = age();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string nameValue = name();
    string contact = mobile();
    string services[2] = {"Checkup", "Surgery"};
    const string selectedService =
        get_choice(services, 2, "Choose a service (Checkup or Surgery):");

    const string appointmentDetails =
        selectedService == "Checkup" ? appointment() : surgery_appointment();

    saveAppointment(nameValue, ageValue, (genderValue == 'M' || genderValue == 'm') ? "Male" : "Female", contact, selectedService, appointmentDetails);

    cout << "\n"
         << "================== APPOINTMENT SUMMARY ==================\n"
         << "Name: " << nameValue << endl
         << "Age: " << ageValue << endl
         << "Gender: " << ((genderValue == 'M' || genderValue == 'm') ? "Male" : "Female") << endl
         << "Mobile: " << contact << endl
         << "Service: " << selectedService << endl
         << appointmentDetails << endl
         << "==========================================================\n";
}

// Program entry point for appointment booking and facility management.
int main()
{
    cout << "\n"
         << "============================================================\n"
         << "                 HOSPITAL APPOINTMENT SYSTEM\n"
         << "                 Your Health, Our Priority\n"
         << "============================================================\n\n";

    try
    {
        HospitalFacilities facilities = {};
        loadAdmissions(facilities);
        string mainOptions[3] = {
            "Book appointment",
            "Ward and room management",
            "Exit"
        };

        while(true)
        {
            const string selection =
                get_choice(mainOptions, 3, "\nMain menu:");
            if(selection == mainOptions[0])
            {
                bookAppointment();
            }
            else if(selection == mainOptions[1])
            {
                manageHospitalFacilities(facilities);
            }
            else
            {
                cout << "Goodbye.\n";
                break;
            }
        }
    }
    catch(const runtime_error& error)
    {
        cerr << "\nUnable to complete operation: " << error.what() << endl;
        return 1;
    }
    return 0;
}






