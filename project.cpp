#include <iostream>  
#include <limits>     // Provides stream-size limits used to clear input buffers.
#include <cctype>     // Provides character classification and conversion functions.
#include <stdexcept>  // Provides the runtime_error exception used for input failures.
#include <string>    
using namespace std;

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
        cout << "Enter your choice: ";
        if(!getline(cin >> ws, choice))
        {
            throw runtime_error("Input ended while waiting for a selection.");
        }

        // Compare both strings in lowercase so choices are case-insensitive.
        for(int i = 0; i < size; i++)
        {
            if(case_sensitivity(choice) == case_sensitivity(options[i]))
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_day = get_choice(available_days, 5, "Select a day:");
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
        cout << "Available Slots:" << endl;
        display_department_doctor(available_slots, 5);
        selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
    cout << "Available Slots:" << endl;
    display_department_doctor(available_slots, 5);
    selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
    cout << "Available Slots:" << endl;
    display_department_doctor(available_slots, 5);
    selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
      cout << "Available Slots:" << endl;
      display_department_doctor(available_slots, 5);
      selected_slot = get_choice(available_slots, 5, "Select a time slot:");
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
    "General Medicine",
    "Cardiology",
    "Dermatology",
    "Orthopedics",
    "Neurology",
    "Pediatrics",
    "Gynecology"
  };
  string available_days[5] = {
    "Monday",
    "Tuesday",
    "Wednesday",
    "Thursday",
    "Friday"
  };
  // Each weekday offers five 30-minute surgery start-time slots.
  string surgery_slots[5] = {
    "9:00 AM - 9:30 AM",
    "11:00 AM - 11:30 AM",
    "1:00 PM - 1:30 PM",
    "3:00 PM - 3:30 PM",
    "5:00 PM - 5:30 PM"
  };

  cout << "Available Departments for Surgery:\n";
  display_department_doctor(departments, 7);
  string selected_department =
      get_choice(departments, 7, "Select a surgery department:");

  cout << "Available Surgery Days:\n";
  display_department_doctor(available_days, 5);
  string selected_day = get_choice(available_days, 5, "Select a surgery day:");

  cout << "Available Surgery Slots for " << selected_day << ":\n";
  display_department_doctor(surgery_slots, 5);
  string selected_slot =
      get_choice(surgery_slots, 5, "Select a surgery time slot:");

  return "Department: " + selected_department +
         "\nDay: " + selected_day +
         "\nSurgery Slot: " + selected_slot;
}

// Program entry point: collect patient details, schedule an appointment, and print the summary.
 int main()
{
     // Print a single welcome banner when the application starts.
     cout << "\n"
          << "============================================================\n"
          << "                 HOSPITAL APPOINTMENT SYSTEM\n"
          << "                 Your Health, Our Priority\n"
          << "============================================================\n\n";

     // Catch input-related runtime errors so the program exits with a clear message.
     try
    {
         // Read gender first and stop if console input has ended.
         char genderValue = gender();
         if(genderValue == '\0')
         {
             throw runtime_error("Input ended while reading gender.");
         }
         // Remove the newline left after extracting the gender character.
         cin.ignore(numeric_limits<streamsize>::max(), '\n');

         // Read and validate the patient's age.
         string ageValue = age();
         cin.ignore(numeric_limits<streamsize>::max(), '\n');

         // Read the remaining patient details.
         string nameValue = name();
         string contact = mobile();

         // Let the patient choose between a routine checkup and surgery booking.
         string services[2] = {"Checkup", "Surgery"};
         string selected_service =
             get_choice(services, 2, "Choose a service (Checkup or Surgery):");

         // Run the appropriate booking flow for the selected service.
         string appointmentDetails;
         if(selected_service == "Checkup")
         {
             appointmentDetails = appointment();
         }
         else
         {
             appointmentDetails = surgery_appointment();
         }

         if(!appointmentDetails.empty())
         {
             // Only print a summary after a complete appointment selection succeeds.
             cout << "\n"
                  << "================== APPOINTMENT SUMMARY ==================\n"
                  << "Name: " << nameValue << endl
                  << "Age: " << ageValue << endl
                  << "Gender: " << ((genderValue == 'M' || genderValue == 'm') ? "Male" : "Female") << endl
                  << "Mobile: " << contact << endl
                  << "Service: " << selected_service << endl
                  << appointmentDetails << endl
                  << "==========================================================\n";
         }
     }
     catch(const runtime_error& error)
     {
         cerr << "\nUnable to complete registration: " << error.what() << endl;
         return 1;
    }
    return 0;
}