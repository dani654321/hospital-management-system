import csv
import os
import tempfile
import tkinter as tk
from pathlib import Path
from tkinter import messagebox, ttk


DEPARTMENTS = (
    "General Medicine",
    "Cardiology",
    "Dermatology",
    "Orthopedics",
    "Neurology",
    "Pediatrics",
    "Gynecology",
)
DAYS = ("Monday", "Tuesday", "Wednesday", "Thursday", "Friday")
TIME_LABELS = {
    1: "9:00 AM - 9:30 AM",
    2: "10:00 AM - 10:30 AM",
    3: "11:00 AM - 11:30 AM",
    4: "12:00 PM - 12:30 PM",
    5: "1:00 PM - 1:30 PM",
    6: "2:00 PM - 2:30 PM",
    7: "3:00 PM - 3:30 PM",
    8: "4:00 PM - 4:30 PM",
    9: "5:00 PM - 5:30 PM",
    10: "6:00 PM - 6:30 PM",
    11: "7:00 PM - 7:30 PM",
    12: "8:00 PM - 8:30 PM",
    13: "9:00 PM - 9:30 PM",
    14: "10:00 PM - 10:30 PM",
}

# Each doctor's slot numbers refer to TIME_LABELS above and preserve the
# order and choices from the original C++ appointment schedules.
CHECKUP_SCHEDULES = {
    "General Medicine": {
        "Dr. Asghar": (2, 3, 6, 7, 8),
        "Dr. Bilal": (2, 5, 6, 9, 11),
        "Dr. Khan": (3, 4, 5, 9, 12),
        "Dr. Ahmed": (1, 3, 5, 8, 12),
        "Dr. Ali": (1, 4, 12, 13, 14),
    },
    "Cardiology": {
        "Dr. Huzaifa": (2, 3, 6, 7, 8),
        "Dr. Basit": (1, 6, 7, 8, 12),
        "Dr. Sana": (3, 6, 7, 9, 14),
        "Dr. Ahmer": (1, 3, 5, 7, 10),
        "Dr. Zainab": (2, 3, 6, 7, 11),
    },
    "Dermatology": {
        "Dr. Ayesha": (2, 3, 6, 7, 8),
        "Dr. Hina": (1, 3, 9, 10, 14),
        "Dr. Sana": (2, 3, 5, 8, 13),
        "Dr. Sarmad": (1, 4, 5, 7, 9),
        "Dr. Zoya": (2, 3, 5, 7, 10),
    },
    "Orthopedics": {
        "Dr. Subhan": (2, 3, 6, 7, 11),
        "Dr. Tariq": (1, 3, 7, 8, 10),
        "Dr. Faizan": (2, 4, 6, 9, 12),
        "Dr. Hamza": (2, 3, 6, 7, 11),
        "Dr. Areeba": (2, 3, 6, 7, 11),
    },
    "Neurology": {
        "Dr. Adeel": (1, 2, 3, 6, 7),
        "Dr. Hummera": (2, 3, 6, 10, 11),
        "Dr. Ehtisham": (1, 2, 4, 13, 14),
        "Dr. Sarah": (3, 5, 9, 11, 14),
        "Dr. Zain": (9, 10, 11, 12, 13),
    },
    "Pediatrics": {
        "Dr. Hassan": (2, 3, 6, 7, 11),
        "Dr. Hafeez": (1, 3, 4, 8, 12),
        "Dr. Babar": (1, 2, 5, 9, 10),
        "Dr. Naseem": (1, 3, 9, 13, 14),
        "Dr. Sadia": (9, 10, 11, 12, 14),
    },
    "Gynecology": {
        "Dr. Hafsa": (2, 3, 6, 7, 11),
        "Dr. Minahil": (1, 3, 5, 8, 12),
        "Dr. Emaan": (1, 3, 7, 9, 12),
        "Dr. Rabia": (3, 4, 7, 10, 13),
        "Dr. Rameen": (10, 11, 12, 13, 14),
    },
}
CHECKUP_SLOTS = {
    department: {
        doctor: tuple(TIME_LABELS[number] for number in slots)
        for doctor, slots in doctors.items()
    }
    for department, doctors in CHECKUP_SCHEDULES.items()
}
SURGERY_DOCTORS = {
    "General Medicine": ("Dr. Asghar", ("7:00 AM - 7:30 AM", "11:00 PM - 11:30 PM")),
    "Cardiology": ("Dr. Huzaifa", ("7:00 AM - 7:30 AM", "8:00 AM - 8:30 AM", "11:00 PM - 11:30 PM")),
    "Dermatology": ("Dr. Ayesha", ("8:00 AM - 8:30 AM", "11:00 PM - 11:30 PM")),
    "Orthopedics": ("Dr. Subhan", ("7:00 AM - 7:30 AM",)),
    "Neurology": ("Dr. Adeel", ("8:00 AM - 8:30 AM", "11:00 PM - 11:30 PM")),
    "Pediatrics": ("Dr. Hassan", ("7:00 AM - 7:30 AM", "8:00 AM - 8:30 AM")),
    "Gynecology": ("Dr. Hafsa", ("11:00 PM - 11:30 PM",)),
}

APPOINTMENT_FIELDS = (
    "PatientName", "Age", "Gender", "Phone", "Service",
    "Department", "Doctor", "Day", "TimeSlot",
)
ADMISSION_FIELDS = (
    "Name", "Age", "Gender", "Phone", "AdmissionType",
    "Department", "WardOrRoom", "SpaceNumber",
)
GENERAL_BEDS = 10
PRIVATE_ROOMS = 4
EMERGENCY_WARDS = ("Emergency Ward 1", "Emergency Ward 2")
EMERGENCY_BEDS = 7


class HospitalStore:
    def __init__(self, directory):
        self.directory = Path(directory)
        self.appointments_path = self.directory / "appointments.csv"
        self.admissions_path = self.directory / "admissions.csv"

    @staticmethod
    def _read_rows(path, fields):
        if not path.exists() or path.stat().st_size == 0:
            return []
        with path.open("r", newline="", encoding="utf-8-sig") as file:
            reader = csv.DictReader(file)
            if reader.fieldnames != list(fields):
                raise ValueError(
                    "{} has an unexpected header. Expected: {}".format(
                        path.name, ", ".join(fields)
                    )
                )
            rows = []
            for line_number, row in enumerate(reader, start=2):
                if None in row or any(value is None for value in row.values()):
                    raise ValueError(
                        "{} has a malformed row at line {}.".format(
                            path.name, line_number
                        )
                    )
                rows.append(row)
            return rows

    @staticmethod
    def _append_row(path, fields, row):
        path.parent.mkdir(parents=True, exist_ok=True)
        write_header = not path.exists() or path.stat().st_size == 0
        with path.open("a", newline="", encoding="utf-8") as file:
            writer = csv.DictWriter(file, fieldnames=fields, lineterminator="\n")
            if write_header:
                writer.writeheader()
            writer.writerow(row)

    @staticmethod
    def _replace_rows(path, fields, rows):
        path.parent.mkdir(parents=True, exist_ok=True)
        temp_path = None
        try:
            with tempfile.NamedTemporaryFile(
                "w",
                newline="",
                encoding="utf-8",
                dir=str(path.parent),
                prefix=path.name + ".",
                suffix=".tmp",
                delete=False,
            ) as file:
                temp_path = Path(file.name)
                writer = csv.DictWriter(file, fieldnames=fields, lineterminator="\n")
                writer.writeheader()
                writer.writerows(rows)
            os.replace(str(temp_path), str(path))
        finally:
            if temp_path is not None and temp_path.exists():
                temp_path.unlink()

    def appointments(self):
        return self._read_rows(self.appointments_path, APPOINTMENT_FIELDS)

    def admissions(self):
        rows = self._read_rows(self.admissions_path, ADMISSION_FIELDS)
        for line_number, row in enumerate(rows, start=2):
            if row["AdmissionType"] not in (
                "General Ward", "Private Patient Room", "Emergency Ward"
            ):
                raise ValueError("admissions.csv has an unknown admission type at line {}.".format(line_number))
            try:
                space_number = int(row["SpaceNumber"])
            except ValueError as error:
                raise ValueError("admissions.csv has an invalid space number at line {}.".format(line_number)) from error
            if row["AdmissionType"] == "General Ward":
                valid = row["Department"] in DEPARTMENTS and 1 <= space_number <= GENERAL_BEDS
            elif row["AdmissionType"] == "Private Patient Room":
                valid = row["Department"] in DEPARTMENTS and 1 <= space_number <= PRIVATE_ROOMS
            else:
                valid = row["WardOrRoom"] in EMERGENCY_WARDS and 1 <= space_number <= EMERGENCY_BEDS
            if not valid:
                raise ValueError("admissions.csv has an invalid location at line {}.".format(line_number))
        return rows

    def slot_is_booked(self, service, doctor, day, slot):
        key = (service.strip().casefold(), doctor.strip().casefold(),
               day.strip().casefold(), slot.strip().casefold())
        return any(
            (
                row["Service"].strip().casefold(),
                row["Doctor"].strip().casefold(),
                row["Day"].strip().casefold(),
                row["TimeSlot"].strip().casefold(),
            ) == key
            for row in self.appointments()
        )

    def save_appointment(self, row):
        if self.slot_is_booked(
            row["Service"], row["Doctor"], row["Day"], row["TimeSlot"]
        ):
            raise ValueError(
                "This doctor already has an appointment at that time on that day."
            )
        self._append_row(self.appointments_path, APPOINTMENT_FIELDS, row)

    def save_admission(self, row):
        self._append_row(self.admissions_path, ADMISSION_FIELDS, row)

    def remove_admission(self, phone):
        rows = self.admissions()
        kept = [row for row in rows if row["Phone"] != phone]
        if len(kept) == len(rows):
            return None
        removed = next(row for row in rows if row["Phone"] == phone)
        self._replace_rows(self.admissions_path, ADMISSION_FIELDS, kept)
        return removed

    def availability(self):
        used_general = {department: set() for department in DEPARTMENTS}
        used_private = {department: set() for department in DEPARTMENTS}
        used_emergency = {ward: set() for ward in EMERGENCY_WARDS}
        for row in self.admissions():
            space = int(row["SpaceNumber"])
            if row["AdmissionType"] == "General Ward":
                used_general[row["Department"]].add(space)
            elif row["AdmissionType"] == "Private Patient Room":
                used_private[row["Department"]].add(space)
            else:
                used_emergency[row["WardOrRoom"]].add(space)
        return used_general, used_private, used_emergency


class HospitalGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("Hospital Management System")
        self.root.geometry("1200x840")
        self.root.minsize(980, 700)
        self.store = HospitalStore(Path(__file__).resolve().parent)
        self._build_ui()
        self.refresh_all()

    def _build_ui(self):
        self.colors = {
            "navy": "#16364A",
            "navy_light": "#244D63",
            "teal": "#11A998",
            "teal_dark": "#087F73",
            "background": "#F2F6F9",
            "surface": "#FFFFFF",
            "text": "#213547",
            "muted": "#667B8B",
            "border": "#DFE8EE",
            "green": "#16825D",
            "green_light": "#E7F5EF",
            "red": "#B54747",
            "red_light": "#FBEDED",
        }
        self.root.configure(bg=self.colors["background"])
        style = ttk.Style()
        style.theme_use("clam")
        style.configure("TFrame", background=self.colors["background"])
        style.configure("TLabel", background=self.colors["background"], foreground=self.colors["text"],
                        font=("Segoe UI", 9))
        style.configure("Title.TLabel", background=self.colors["surface"],
                        foreground=self.colors["navy"], font=("Segoe UI", 11, "bold"))
        style.configure("Section.TLabelframe", background=self.colors["surface"],
                        bordercolor=self.colors["border"], relief="solid", borderwidth=1)
        style.configure("Section.TLabelframe.Label", background=self.colors["surface"],
                        foreground=self.colors["navy"], font=("Segoe UI", 10, "bold"))
        style.configure("Card.TFrame", background=self.colors["surface"],
                        borderwidth=1, relief="solid")
        style.configure("CardValue.TLabel", background=self.colors["surface"],
                        foreground=self.colors["navy"], font=("Segoe UI", 19, "bold"))
        style.configure("CardCaption.TLabel", background=self.colors["surface"],
                        foreground=self.colors["muted"], font=("Segoe UI", 9))
        style.configure("TNotebook", background=self.colors["background"], borderwidth=0)
        style.configure("TNotebook.Tab", padding=(18, 10), font=("Segoe UI", 10, "bold"),
                        background="#E7EEF3", foreground=self.colors["muted"])
        style.map("TNotebook.Tab",
                  background=[("selected", self.colors["surface"])],
                  foreground=[("selected", self.colors["teal_dark"])])
        style.configure("TEntry", padding=(8, 7), fieldbackground=self.colors["surface"])
        style.configure("TCombobox", padding=(7, 6), fieldbackground=self.colors["surface"])
        style.configure("Treeview", rowheight=30, font=("Segoe UI", 9),
                        background=self.colors["surface"], fieldbackground=self.colors["surface"],
                        foreground=self.colors["text"], bordercolor=self.colors["border"],
                        borderwidth=0)
        style.configure("Treeview.Heading", padding=(8, 8), font=("Segoe UI", 9, "bold"),
                        background="#EAF1F5", foreground=self.colors["navy"], relief="flat")
        style.map("Treeview.Heading", background=[("active", "#DDE9EF")])
        style.map("Treeview",
                  background=[("selected", self.colors["navy_light"])],
                  foreground=[("selected", "#FFFFFF")])
        style.configure("Primary.TButton", padding=(14, 8), font=("Segoe UI", 9, "bold"),
                        background=self.colors["teal"], foreground="#FFFFFF", borderwidth=0)
        style.map("Primary.TButton",
                  background=[("active", self.colors["teal_dark"]), ("disabled", "#A9C9C4")],
                  foreground=[("disabled", "#EFF5F4")])
        style.configure("Secondary.TButton", padding=(11, 7), font=("Segoe UI", 9, "bold"),
                        background="#E8F0F4", foreground=self.colors["navy"], borderwidth=0)
        style.map("Secondary.TButton", background=[("active", "#D8E5EB")])
        style.configure("Danger.TButton", padding=(11, 7), font=("Segoe UI", 9, "bold"),
                        background=self.colors["red_light"], foreground=self.colors["red"],
                        borderwidth=0)
        style.map("Danger.TButton", background=[("active", "#F4DCDC")])

        self._build_header()
        self._build_summary_cards()

        self.tabs = ttk.Notebook(self.root)
        self.tabs.pack(fill="both", expand=True, padx=22, pady=(0, 18))
        self.booking_tab = ttk.Frame(self.tabs, padding=14)
        self.wards_tab = ttk.Frame(self.tabs, padding=14)
        self.tabs.add(self.booking_tab, text="  Appointments  ")
        self.tabs.add(self.wards_tab, text="  Wards & Rooms  ")
        self._build_booking_tab()
        self._build_wards_tab()

    def _build_header(self):
        self.header_canvas = tk.Canvas(
            self.root, height=142, highlightthickness=0, bd=0, bg=self.colors["navy"]
        )
        self.header_canvas.pack(fill="x", padx=22, pady=(18, 14))
        self.header_canvas.bind("<Configure>", self._draw_header)

    def _draw_header(self, event=None):
        canvas = self.header_canvas
        width = max(canvas.winfo_width(), 500)
        height = 142
        canvas.delete("all")
        canvas.create_rectangle(0, 0, width, height, fill=self.colors["navy"], outline="")
        canvas.create_oval(width - 255, -130, width + 15, 140,
                           fill=self.colors["navy_light"], outline="")
        canvas.create_oval(width - 175, 68, width - 18, 225,
                           fill="#1B4258", outline="")

        # A simple medical-cross badge gives the banner a lightweight custom graphic.
        canvas.create_oval(24, 27, 88, 91, fill="#FFFFFF", outline="")
        canvas.create_rectangle(49, 39, 63, 79, fill=self.colors["teal"], outline="")
        canvas.create_rectangle(36, 52, 76, 66, fill=self.colors["teal"], outline="")
        canvas.create_text(
            108, 48, anchor="w", text="HOSPITAL MANAGEMENT",
            fill="#A9DCD5", font=("Segoe UI", 9, "bold"), tags="header_text"
        )
        canvas.create_text(
            106, 76, anchor="w", text="Care, coordinated.",
            fill="#FFFFFF", font=("Segoe UI", 23, "bold"), tags="header_text"
        )
        canvas.create_text(
            108, 108, anchor="w",
            text="Appointments  ·  Admissions  ·  Ward availability",
            fill="#D1E0E8", font=("Segoe UI", 10), tags="header_text"
        )

        pulse_x = width - 260
        pulse_y = 73
        points = (
            pulse_x, pulse_y,
            pulse_x + 42, pulse_y,
            pulse_x + 54, pulse_y - 19,
            pulse_x + 68, pulse_y + 20,
            pulse_x + 82, pulse_y - 5,
            pulse_x + 96, pulse_y,
            pulse_x + 145, pulse_y,
        )
        canvas.create_line(*points, fill="#72D8C8", width=3, smooth=True)
        canvas.create_text(
            width - 28, 112, anchor="e", text="YOUR HEALTH, OUR PRIORITY",
            fill="#D1E0E8", font=("Segoe UI", 8, "bold")
        )

    def _build_summary_cards(self):
        cards = ttk.Frame(self.root)
        cards.pack(fill="x", padx=22, pady=(0, 14))
        self.summary_appointments = tk.StringVar(value="0")
        self.summary_admissions = tk.StringVar(value="0")
        self.summary_slots = tk.StringVar(value="0")
        entries = (
            ("Appointments", self.summary_appointments, "Saved bookings"),
            ("Active admissions", self.summary_admissions, "Patients currently admitted"),
            ("Open slots", self.summary_slots, "For the selected doctor and day"),
        )
        for column, (title, value, caption) in enumerate(entries):
            card = ttk.Frame(cards, style="Card.TFrame", padding=(14, 10))
            card.grid(row=0, column=column, sticky="ew", padx=(0 if column == 0 else 10, 0))
            ttk.Label(card, textvariable=value, style="CardValue.TLabel").pack(anchor="w")
            ttk.Label(card, text=title, style="Title.TLabel").pack(anchor="w", pady=(0, 2))
            ttk.Label(card, text=caption, style="CardCaption.TLabel").pack(anchor="w")
            cards.columnconfigure(column, weight=1)

    def _build_booking_tab(self):
        form = ttk.LabelFrame(
            self.booking_tab, text="Book an appointment", style="Section.TLabelframe", padding=12
        )
        form.pack(fill="x")
        self.patient_name = tk.StringVar()
        self.patient_age = tk.StringVar()
        self.patient_gender = tk.StringVar(value="Male")
        self.patient_phone = tk.StringVar()
        self.service = tk.StringVar(value="Checkup")
        self.app_department = tk.StringVar(value=DEPARTMENTS[0])
        self.app_doctor = tk.StringVar()
        self.app_day = tk.StringVar(value=DAYS[0])

        fields = (
            ("Patient name", self.patient_name, "entry"),
            ("Age", self.patient_age, "entry"),
            ("Gender", self.patient_gender, "gender"),
            ("Phone", self.patient_phone, "entry"),
            ("Service", self.service, "service"),
            ("Department", self.app_department, "department"),
            ("Doctor", self.app_doctor, "doctor"),
            ("Weekday", self.app_day, "day"),
        )
        self.app_doctor_combo = None
        for index, (label, variable, kind) in enumerate(fields):
            row, column = divmod(index, 4)
            cell = ttk.Frame(form)
            cell.grid(row=row, column=column, sticky="ew", padx=6, pady=5)
            ttk.Label(cell, text=label).pack(anchor="w")
            if kind == "entry":
                widget = ttk.Entry(cell, textvariable=variable)
            else:
                values = {
                    "gender": ("Male", "Female"),
                    "service": ("Checkup", "Surgery"),
                    "department": DEPARTMENTS,
                    "day": DAYS,
                    "doctor": (),
                }[kind]
                widget = ttk.Combobox(
                    cell, textvariable=variable, values=values, state="readonly"
                )
                if kind == "doctor":
                    self.app_doctor_combo = widget
            widget.pack(fill="x", pady=(3, 0))
            if kind in ("service", "department", "doctor", "day"):
                variable.trace_add("write", self._booking_selection_changed)
        for column in range(4):
            form.columnconfigure(column, weight=1)

        slot_panel = ttk.LabelFrame(
            self.booking_tab, text="Time slots", style="Section.TLabelframe", padding=10
        )
        slot_panel.pack(fill="both", expand=True, pady=(12, 0))
        self.slot_tree = self._make_tree(
            slot_panel, ("time", "status"), ("Time slot", "Status"), height=6
        )
        self.slot_tree.pack(fill="both", expand=True)
        self.slot_tree.bind("<<TreeviewSelect>>", lambda _event: None)
        slot_actions = ttk.Frame(slot_panel)
        slot_actions.pack(fill="x", pady=(8, 0))
        ttk.Button(
            slot_actions, text="Refresh", style="Secondary.TButton", command=self.refresh_all
        ).pack(side="left")
        ttk.Button(
            slot_actions, text="Book selected available slot", style="Primary.TButton",
            command=self.book_appointment
        ).pack(side="right")

        records = ttk.LabelFrame(
            self.booking_tab, text="Saved appointments", style="Section.TLabelframe", padding=10
        )
        records.pack(fill="both", expand=True, pady=(12, 0))
        self.appointments_tree = self._make_tree(
            records,
            ("name", "service", "department", "doctor", "day", "time", "phone"),
            ("Patient", "Service", "Department", "Doctor", "Day", "Time slot", "Phone"),
            height=6,
        )
        self.appointments_tree.pack(fill="both", expand=True)
        self._update_doctors()

    def _build_wards_tab(self):
        body = ttk.Frame(self.wards_tab)
        body.pack(fill="both", expand=True)
        admission_form = ttk.LabelFrame(
            body, text="Admit a patient", style="Section.TLabelframe", padding=12
        )
        admission_form.pack(side="left", fill="y", padx=(0, 10))
        self.admit_name = tk.StringVar()
        self.admit_age = tk.StringVar()
        self.admit_gender = tk.StringVar(value="Male")
        self.admit_phone = tk.StringVar()
        self.admit_type = tk.StringVar(value="General Ward")
        self.admit_department = tk.StringVar(value=DEPARTMENTS[0])
        self.admit_ward = tk.StringVar(value=EMERGENCY_WARDS[0])

        self._labeled_entry(admission_form, "Patient name", self.admit_name)
        self._labeled_entry(admission_form, "Age", self.admit_age)
        self._labeled_combo(admission_form, "Gender", self.admit_gender, ("Male", "Female"))
        self._labeled_entry(admission_form, "Phone", self.admit_phone)
        self.admission_type_combo = self._labeled_combo(
            admission_form,
            "Admission type",
            self.admit_type,
            ("General Ward", "Private Patient Room", "Emergency Ward"),
        )
        self.admission_department_combo = self._labeled_combo(
            admission_form, "Department", self.admit_department, DEPARTMENTS
        )
        self.admission_ward_combo = self._labeled_combo(
            admission_form, "Emergency ward", self.admit_ward, EMERGENCY_WARDS
        )
        self.admit_type.trace_add("write", self._update_admission_fields)
        ttk.Button(
            admission_form, text="Admit patient", style="Primary.TButton",
            command=self.admit_patient
        ).pack(
            fill="x", pady=(12, 0)
        )

        availability = ttk.LabelFrame(
            body, text="Bed and room availability", style="Section.TLabelframe", padding=10
        )
        availability.pack(side="left", fill="both", expand=True)
        self.availability_tree = self._make_tree(
            availability,
            ("location", "general", "private"),
            ("Department / ward", "General beds available", "Private rooms available"),
            height=9,
        )
        self.availability_tree.pack(fill="both", expand=True)
        self.total_capacity = ttk.Label(availability, text="")
        self.total_capacity.pack(anchor="w", pady=(8, 0))

        active = ttk.LabelFrame(
            self.wards_tab, text="Active admissions", style="Section.TLabelframe", padding=10
        )
        active.pack(fill="both", expand=True, pady=(12, 0))
        self.admissions_tree = self._make_tree(
            active,
            ("name", "type", "department", "location", "space", "phone"),
            ("Patient", "Admission type", "Department", "Ward / room", "Space", "Phone"),
            height=6,
        )
        self.admissions_tree.pack(fill="both", expand=True)
        actions = ttk.Frame(active)
        actions.pack(fill="x", pady=(8, 0))
        self.discharge_phone = tk.StringVar()
        ttk.Label(actions, text="Phone to discharge:").pack(side="left")
        ttk.Entry(actions, textvariable=self.discharge_phone, width=24).pack(
            side="left", padx=8
        )
        ttk.Button(
            actions, text="Discharge patient", style="Danger.TButton",
            command=self.discharge_patient
        ).pack(
            side="left"
        )
        ttk.Button(
            actions, text="Refresh", style="Secondary.TButton", command=self.refresh_all
        ).pack(side="right")
        self._update_admission_fields()

    @staticmethod
    def _make_tree(parent, columns, headings, height=8):
        tree = ttk.Treeview(parent, columns=columns, show="headings", height=height)
        for column, heading in zip(columns, headings):
            tree.heading(column, text=heading)
            width = 145
            if column in ("time", "TimeSlot"):
                width = 185
            elif column in ("phone", "Phone"):
                width = 135
            elif column in ("status", "space", "SpaceNumber"):
                width = 105
            tree.column(column, width=width, minwidth=75, anchor="w", stretch=True)
        tree.tag_configure("available", foreground="#16825D", background="#F0F8F4")
        tree.tag_configure("booked", foreground="#B54747", background="#FBEDED")
        tree.tag_configure("stripe", background="#F6F9FB")
        return tree

    @staticmethod
    def _labeled_entry(parent, label, variable):
        cell = ttk.Frame(parent)
        cell.pack(fill="x", pady=4)
        ttk.Label(cell, text=label).pack(anchor="w")
        ttk.Entry(cell, textvariable=variable).pack(fill="x", pady=(3, 0))

    @staticmethod
    def _labeled_combo(parent, label, variable, values):
        cell = ttk.Frame(parent)
        cell.pack(fill="x", pady=4)
        ttk.Label(cell, text=label).pack(anchor="w")
        combo = ttk.Combobox(
            cell, textvariable=variable, values=values, state="readonly"
        )
        combo.pack(fill="x", pady=(3, 0))
        return combo

    def _update_doctors(self):
        department = self.app_department.get()
        if self.service.get() == "Surgery":
            doctors = (SURGERY_DOCTORS[department][0],)
        else:
            doctors = tuple(CHECKUP_SLOTS[department])
        self.app_doctor_combo["values"] = doctors
        if self.app_doctor.get() not in doctors:
            self.app_doctor.set(doctors[0])
        self._refresh_slots()

    def _booking_selection_changed(self, *_args):
        if not hasattr(self, "app_doctor_combo"):
            return
        self._update_doctors()

    def _refresh_slots(self):
        if not hasattr(self, "slot_tree"):
            return
        for item in self.slot_tree.get_children():
            self.slot_tree.delete(item)
        if hasattr(self, "summary_slots"):
            self.summary_slots.set("0")
        department = self.app_department.get()
        doctor = self.app_doctor.get()
        if self.service.get() == "Surgery":
            slots = SURGERY_DOCTORS[department][1]
        else:
            slots = CHECKUP_SLOTS[department].get(doctor, ())
        if not doctor or not self.app_day.get():
            return
        try:
            for slot in slots:
                status = (
                    "Booked"
                    if self.store.slot_is_booked(
                        self.service.get(), doctor, self.app_day.get(), slot
                    )
                    else "Available"
                )
                tag = "booked" if status == "Booked" else "available"
                self.slot_tree.insert("", "end", values=(slot, status), tags=(tag,))
            self.summary_slots.set(
                str(sum(
                    1 for item in self.slot_tree.get_children()
                    if self.slot_tree.item(item, "values")[1] == "Available"
                ))
            )
        except (OSError, csv.Error, ValueError) as error:
            messagebox.showerror("Could not load time slots", str(error), parent=self.root)

    @staticmethod
    def _validate_person(name, age, gender, phone):
        if not name.strip():
            raise ValueError("Enter the patient's name.")
        if not age.isdigit():
            raise ValueError("Age must contain digits only.")
        if gender not in ("Male", "Female"):
            raise ValueError("Choose a valid gender.")
        if not phone or not any(character.isdigit() for character in phone):
            raise ValueError("Enter a valid phone number.")
        if any(character not in "0123456789+-() " for character in phone):
            raise ValueError("Phone numbers may contain digits and + - ( ) separators.")
        if any(character in name for character in ",\r\n"):
            raise ValueError("Names cannot contain commas or line breaks in the shared CSV format.")

    def book_appointment(self):
        try:
            name = self.patient_name.get().strip()
            age = self.patient_age.get().strip()
            gender = self.patient_gender.get()
            phone = self.patient_phone.get().strip()
            self._validate_person(name, age, gender, phone)
            selected = self.slot_tree.selection()
            if not selected:
                raise ValueError("Select an available time slot.")
            slot, status = self.slot_tree.item(selected[0], "values")
            if status != "Available":
                raise ValueError("That time slot is already booked. Select an available slot.")
            department = self.app_department.get()
            doctor = self.app_doctor.get()
            day = self.app_day.get()
            service = self.service.get()
            if self.store.slot_is_booked(service, doctor, day, slot):
                raise ValueError("That time slot was just booked. Choose another available slot.")
            row = {
                "PatientName": name,
                "Age": age,
                "Gender": gender,
                "Phone": phone,
                "Service": service,
                "Department": department,
                "Doctor": doctor,
                "Day": day,
                "TimeSlot": slot,
            }
            self.store.save_appointment(row)
            self.patient_name.set("")
            self.patient_age.set("")
            self.patient_phone.set("")
            self.refresh_all()
            messagebox.showinfo("Appointment booked", "The appointment has been saved.", parent=self.root)
        except (OSError, csv.Error, ValueError) as error:
            messagebox.showerror("Could not book appointment", str(error), parent=self.root)

    def _update_admission_fields(self, *_args):
        if not hasattr(self, "admit_type"):
            return
        kind = self.admit_type.get()
        self.admission_department_combo.configure(
            state="disabled" if kind == "Emergency Ward" else "readonly"
        )
        self.admission_ward_combo.configure(
            state="readonly" if kind == "Emergency Ward" else "disabled"
        )

    def admit_patient(self):
        try:
            name = self.admit_name.get().strip()
            age = self.admit_age.get().strip()
            gender = self.admit_gender.get()
            phone = self.admit_phone.get().strip()
            self._validate_person(name, age, gender, phone)
            rows = self.store.admissions()
            if any(row["Phone"] == phone for row in rows):
                raise ValueError("This phone number already has an active admission.")
            kind = self.admit_type.get()
            if kind == "Emergency Ward":
                department = ""
                location = self.admit_ward.get()
                capacity = EMERGENCY_BEDS
                taken = {
                    int(row["SpaceNumber"])
                    for row in rows
                    if row["AdmissionType"] == kind and row["WardOrRoom"] == location
                }
            else:
                department = self.admit_department.get()
                location = kind
                capacity = GENERAL_BEDS if kind == "General Ward" else PRIVATE_ROOMS
                taken = {
                    int(row["SpaceNumber"])
                    for row in rows
                    if row["AdmissionType"] == kind and row["Department"] == department
                }
            space = next((number for number in range(1, capacity + 1) if number not in taken), None)
            if space is None:
                raise ValueError("No spaces are available in the selected ward or department.")
            self.store.save_admission(
                {
                    "Name": name,
                    "Age": age,
                    "Gender": gender,
                    "Phone": phone,
                    "AdmissionType": kind,
                    "Department": department,
                    "WardOrRoom": location,
                    "SpaceNumber": str(space),
                }
            )
            self.admit_name.set("")
            self.admit_age.set("")
            self.admit_phone.set("")
            self.refresh_all()
            messagebox.showinfo(
                "Patient admitted",
                "{} assigned to {}, space {}.".format(name, location, space),
                parent=self.root,
            )
        except (OSError, csv.Error, ValueError) as error:
            messagebox.showerror("Could not admit patient", str(error), parent=self.root)

    def discharge_patient(self):
        phone = self.discharge_phone.get().strip()
        if not phone:
            messagebox.showerror("Discharge patient", "Enter the patient's phone number.", parent=self.root)
            return
        try:
            removed = self.store.remove_admission(phone)
            if removed is None:
                messagebox.showinfo(
                    "Discharge patient", "No active admission was found for that phone number.", parent=self.root
                )
                return
            self.discharge_phone.set("")
            self.refresh_all()
            messagebox.showinfo(
                "Patient discharged",
                "{} has been discharged.".format(removed["Name"]),
                parent=self.root,
            )
        except (OSError, csv.Error, ValueError) as error:
            messagebox.showerror("Could not discharge patient", str(error), parent=self.root)

    @staticmethod
    def _clear_tree(tree):
        for item in tree.get_children():
            tree.delete(item)

    def refresh_all(self):
        self._refresh_slots()
        try:
            appointments = self.store.appointments()
            self._clear_tree(self.appointments_tree)
            for row in appointments:
                row_number = len(self.appointments_tree.get_children())
                tags = ("stripe",) if row_number % 2 else ()
                self.appointments_tree.insert(
                    "",
                    "end",
                    values=(
                        row["PatientName"],
                        row["Service"],
                        row["Department"],
                        row["Doctor"],
                        row["Day"],
                        row["TimeSlot"],
                        row["Phone"],
                    ),
                    tags=tags,
                )
            admissions = self.store.admissions()
            self._clear_tree(self.admissions_tree)
            for row in admissions:
                row_number = len(self.admissions_tree.get_children())
                self.admissions_tree.insert(
                    "",
                    "end",
                    values=(
                        row["Name"],
                        row["AdmissionType"],
                        row["Department"] or "-",
                        row["WardOrRoom"],
                        row["SpaceNumber"],
                        row["Phone"],
                    ),
                    tags=("stripe",) if row_number % 2 else (),
                )
            self.summary_appointments.set(str(len(appointments)))
            self.summary_admissions.set(str(len(admissions)))
            self._refresh_availability()
        except (OSError, csv.Error, ValueError) as error:
            messagebox.showerror("Could not load saved records", str(error), parent=self.root)

    def _refresh_availability(self):
        used_general, used_private, used_emergency = self.store.availability()
        self._clear_tree(self.availability_tree)
        for department in DEPARTMENTS:
            row_number = len(self.availability_tree.get_children())
            self.availability_tree.insert(
                "",
                "end",
                values=(
                    department,
                    "{}/{}".format(GENERAL_BEDS - len(used_general[department]), GENERAL_BEDS),
                    "{}/{}".format(PRIVATE_ROOMS - len(used_private[department]), PRIVATE_ROOMS),
                ),
                tags=("stripe",) if row_number % 2 else (),
            )
        for ward in EMERGENCY_WARDS:
            row_number = len(self.availability_tree.get_children())
            self.availability_tree.insert(
                "",
                "end",
                values=(
                    ward,
                    "{}/{}".format(EMERGENCY_BEDS - len(used_emergency[ward]), EMERGENCY_BEDS),
                    "—",
                ),
                tags=("stripe",) if row_number % 2 else (),
            )
        occupied = (
            sum(map(len, used_general.values()))
            + sum(map(len, used_private.values()))
            + sum(map(len, used_emergency.values()))
        )
        capacity = len(DEPARTMENTS) * (GENERAL_BEDS + PRIVATE_ROOMS) + len(EMERGENCY_WARDS) * EMERGENCY_BEDS
        self.total_capacity.configure(
            text="Total patient spaces: {} | Occupied: {} | Available: {}".format(
                capacity, occupied, capacity - occupied
            )
        )


def main():
    root = tk.Tk()
    HospitalGUI(root)
    root.mainloop()


if __name__ == "__main__":
    main()
