#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;
using namespace System::IO;

// Assignment structure
public ref class Assignment
{
public:
    String^ title;
    String^ subject;
    DateTime dueDate;
    String^ status;

    Assignment(String^ t, String^ s, DateTime d)
    {
        title = t;
        subject = s;
        dueDate = d;
        status = "Not Completed";
    }
};

// Add Assignment Window
public ref class AddAssignmentForm : public Form
{
private:
    TextBox^ titleBox;
    TextBox^ subjectBox;
    DateTimePicker^ dueDatePicker;
    Button^ saveButton;
    Button^ cancelButton;

public:
    Assignment^ CreatedAssignment;


    // Modern Add Assignment Window
    AddAssignmentForm()
    {
        this->Text = "Add Assignment";
        this->Size = Drawing::Size(550, 480);
        this->MinimumSize = Drawing::Size(550, 480);
        this->StartPosition = FormStartPosition::CenterParent;
        this->BackColor = Color::FromArgb(245, 247, 251);
        this->MaximizeBox = false;

        // Main white panel
        Panel^ mainPanel = gcnew Panel();
        mainPanel->Location = Point(25, 20);
        mainPanel->Size = Drawing::Size(485, 405);
        mainPanel->BackColor = Color::White;

        // Heading
        Label^ heading = gcnew Label();
        heading->Text = "Add New Assignment";
        heading->Font = gcnew Drawing::Font(
            "Arial", 20, FontStyle::Bold);
        heading->ForeColor = Color::FromArgb(30, 41, 59);
        heading->Location = Point(25, 20);
        heading->AutoSize = true;

        Label^ subtitle = gcnew Label();
        subtitle->Text = "Enter the details of your schoolwork below.";
        subtitle->Font = gcnew Drawing::Font("Arial", 9);
        subtitle->ForeColor = Color::FromArgb(100, 116, 139);
        subtitle->Location = Point(27, 58);
        subtitle->AutoSize = true;

        // Assignment title
        Label^ titleLabel = gcnew Label();
        titleLabel->Text = "ASSIGNMENT TITLE";
        titleLabel->Font = gcnew Drawing::Font(
            "Arial", 9, FontStyle::Bold);
        titleLabel->ForeColor = Color::FromArgb(71, 85, 105);
        titleLabel->Location = Point(27, 105);
        titleLabel->AutoSize = true;

        titleBox = gcnew TextBox();
        titleBox->Location = Point(27, 130);
        titleBox->Size = Drawing::Size(420, 32);
        titleBox->Font = gcnew Drawing::Font("Arial", 11);
        titleBox->BorderStyle = BorderStyle::FixedSingle;

        // Subject
        Label^ subjectLabel = gcnew Label();
        subjectLabel->Text = "SUBJECT OR CLASS";
        subjectLabel->Font = gcnew Drawing::Font(
            "Arial", 9, FontStyle::Bold);
        subjectLabel->ForeColor = Color::FromArgb(71, 85, 105);
        subjectLabel->Location = Point(27, 180);
        subjectLabel->AutoSize = true;

        subjectBox = gcnew TextBox();
        subjectBox->Location = Point(27, 205);
        subjectBox->Size = Drawing::Size(420, 32);
        subjectBox->Font = gcnew Drawing::Font("Arial", 11);
        subjectBox->BorderStyle = BorderStyle::FixedSingle;

        // Due date
        Label^ dateLabel = gcnew Label();
        dateLabel->Text = "DUE DATE";
        dateLabel->Font = gcnew Drawing::Font(
            "Arial", 9, FontStyle::Bold);
        dateLabel->ForeColor = Color::FromArgb(71, 85, 105);
        dateLabel->Location = Point(27, 255);
        dateLabel->AutoSize = true;

        dueDatePicker = gcnew DateTimePicker();
        dueDatePicker->Location = Point(27, 280);
        dueDatePicker->Size = Drawing::Size(420, 32);
        dueDatePicker->Font = gcnew Drawing::Font("Arial", 10);
        dueDatePicker->Format = DateTimePickerFormat::Custom;
        dueDatePicker->CustomFormat = "MMMM dd, yyyy";

        // Save button
        saveButton = gcnew Button();
        saveButton->Text = "Save Assignment";
        saveButton->Location = Point(27, 340);
        saveButton->Size = Drawing::Size(200, 42);
        saveButton->BackColor = Color::FromArgb(37, 99, 235);
        saveButton->ForeColor = Color::White;
        saveButton->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        saveButton->FlatStyle = FlatStyle::Flat;
        saveButton->FlatAppearance->BorderSize = 0;
        saveButton->Click += gcnew EventHandler(
            this, &AddAssignmentForm::SaveAssignment);

        // Cancel button
        cancelButton = gcnew Button();
        cancelButton->Text = "Cancel";
        cancelButton->Location = Point(247, 340);
        cancelButton->Size = Drawing::Size(200, 42);
        cancelButton->BackColor = Color::FromArgb(226, 232, 240);
        cancelButton->ForeColor = Color::FromArgb(51, 65, 85);
        cancelButton->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        cancelButton->FlatStyle = FlatStyle::Flat;
        cancelButton->FlatAppearance->BorderSize = 0;
        cancelButton->Click += gcnew EventHandler(
            this, &AddAssignmentForm::CancelAssignment);

        // Add controls to panel
        mainPanel->Controls->Add(heading);
        mainPanel->Controls->Add(subtitle);
        mainPanel->Controls->Add(titleLabel);
        mainPanel->Controls->Add(titleBox);
        mainPanel->Controls->Add(subjectLabel);
        mainPanel->Controls->Add(subjectBox);
        mainPanel->Controls->Add(dateLabel);
        mainPanel->Controls->Add(dueDatePicker);
        mainPanel->Controls->Add(saveButton);
        mainPanel->Controls->Add(cancelButton);

        this->Controls->Add(mainPanel);

        this->AcceptButton = saveButton;
        this->CancelButton = cancelButton;
    }


    void SaveAssignment(Object^ sender, EventArgs^ e)
    {
        if (String::IsNullOrWhiteSpace(titleBox->Text) ||
            String::IsNullOrWhiteSpace(subjectBox->Text))
        {
            MessageBox::Show(
                "Please enter an assignment title and subject.");
            return;
        }

        CreatedAssignment = gcnew Assignment(
            titleBox->Text,
            subjectBox->Text,
            dueDatePicker->Value.Date
        );

        this->DialogResult = System::Windows::Forms::DialogResult::OK;
        this->Close();
    }

    void CancelAssignment(Object^ sender, EventArgs^ e)
    {
        this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        this->Close();
    }
};

// Main Homework Tracker Window
public ref class TrackerForm : public Form
{
private:
    Label^ titleLabel;

    Button^ addButton;
    Button^ viewButton;
    Button^ updateButton;
    Button^ deadlinesButton;
    Button^ searchButton;
    Button^ deleteButton;
    Button^ dashboardButton;
    Button^ exitButton;

    List<Assignment^>^ assignments;

    TextBox^ searchBox;
    DataGridView^ searchGrid;
    Form^ updateForm;
    ComboBox^ updateAssignmentBox;
    ComboBox^ updateStatusBox;

    Form^ deleteForm;
    ComboBox^ deleteAssignmentBox;

public:


    TrackerForm()
    {
        assignments = gcnew List<Assignment^>();

        LoadAssignments();

        this->Text = "Personal Homework Tracker";
        this->Size = Drawing::Size(1000, 650);
        this->MinimumSize = Drawing::Size(1000, 650);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::FromArgb(245, 247, 251);

        // Sidebar
        Panel^ sidebar = gcnew Panel();
        sidebar->Location = Point(0, 0);
        sidebar->Size = Drawing::Size(230, 650);
        sidebar->BackColor = Color::FromArgb(24, 35, 58);

        Label^ appName = gcnew Label();
        appName->Text = "STUDY TRACKER";
        appName->Font = gcnew Drawing::Font(
            "Arial", 15, FontStyle::Bold);
        appName->ForeColor = Color::White;
        appName->Location = Point(25, 35);
        appName->Size = Drawing::Size(190, 35);

        Label^ menuLabel = gcnew Label();
        menuLabel->Text = "MAIN MENU";
        menuLabel->Font = gcnew Drawing::Font(
            "Arial", 9, FontStyle::Bold);
        menuLabel->ForeColor = Color::FromArgb(150, 165, 190);
        menuLabel->Location = Point(25, 110);
        menuLabel->AutoSize = true;

        // Dashboard Button
        dashboardButton = gcnew Button();
        dashboardButton->Text = "Dashboard";
        dashboardButton->Location = Point(15, 145);
        dashboardButton->Size = Drawing::Size(200, 48);
        dashboardButton->BackColor = Color::FromArgb(37, 99, 235);
        dashboardButton->ForeColor = Color::White;
        dashboardButton->FlatStyle = FlatStyle::Flat;
        dashboardButton->FlatAppearance->BorderSize = 0;
        dashboardButton->Click += gcnew EventHandler(
            this, &TrackerForm::ShowDashboard);

        // Add Assignment Button
        addButton = gcnew Button();
        addButton->Text = "Add Assignment";
        addButton->Location = Point(15, 205);
        addButton->Size = Drawing::Size(200, 48);

        // View Assignments Button
        viewButton = gcnew Button();
        viewButton->Text = "View Assignments";
        viewButton->Location = Point(15, 265);
        viewButton->Size = Drawing::Size(200, 48);

        // Update Status Button
        updateButton = gcnew Button();
        updateButton->Text = "Update Status";
        updateButton->Location = Point(15, 325);
        updateButton->Size = Drawing::Size(200, 48);

        // Upcoming Deadlines Button
        deadlinesButton = gcnew Button();
        deadlinesButton->Text = "Upcoming Deadlines";
        deadlinesButton->Location = Point(15, 385);
        deadlinesButton->Size = Drawing::Size(200, 48);

        // Search Assignments Button
        searchButton = gcnew Button();
        searchButton->Text = "Search Assignments";
        searchButton->Location = Point(15, 445);
        searchButton->Size = Drawing::Size(200, 48);

        // Delete Assignment Button
        deleteButton = gcnew Button();
        deleteButton->Text = "Delete Assignment";
        deleteButton->Location = Point(15, 505);
        deleteButton->Size = Drawing::Size(200, 48);

        // Style remaining buttons
        array<Button^>^ buttons = {
    addButton,
    viewButton,
    updateButton,
    deadlinesButton,
    searchButton,
    deleteButton
        };

        for each (Button ^ button in buttons)
        {
            button->BackColor = Color::FromArgb(36, 49, 75);
            button->ForeColor = Color::White;
            button->FlatStyle = FlatStyle::Flat;
            button->FlatAppearance->BorderSize = 0;
            button->Font = gcnew Drawing::Font(
                "Arial", 10, FontStyle::Regular);
        }

        // Connect buttons
        addButton->Click += gcnew EventHandler(
            this, &TrackerForm::AddAssignment);

        viewButton->Click += gcnew EventHandler(
            this, &TrackerForm::ViewAssignments);

        updateButton->Click += gcnew EventHandler(
            this, &TrackerForm::UpdateStatus);

        deadlinesButton->Click += gcnew EventHandler(
            this, &TrackerForm::UpcomingDeadlines);

        searchButton->Click += gcnew EventHandler(
            this, &TrackerForm::SearchAssignments);

        deleteButton->Click += gcnew EventHandler(
            this, &TrackerForm::DeleteAssignment);

        // Exit Button
        exitButton = gcnew Button();
        exitButton->Text = "Exit Application";
        exitButton->Location = Point(15, 570);
        exitButton->Size = Drawing::Size(200, 45);
        exitButton->BackColor = Color::FromArgb(153, 45, 55);
        exitButton->ForeColor = Color::White;
        exitButton->FlatStyle = FlatStyle::Flat;
        exitButton->FlatAppearance->BorderSize = 0;
        exitButton->Click += gcnew EventHandler(
            this, &TrackerForm::ExitApplication);

        // Add sidebar controls
        sidebar->Controls->Add(appName);
        sidebar->Controls->Add(menuLabel);
        sidebar->Controls->Add(dashboardButton);
        sidebar->Controls->Add(addButton);
        sidebar->Controls->Add(viewButton);
        sidebar->Controls->Add(updateButton);
        sidebar->Controls->Add(deadlinesButton);
        sidebar->Controls->Add(exitButton);
        sidebar->Controls->Add(searchButton);
        sidebar->Controls->Add(deleteButton);

        // Main content area
        Panel^ contentPanel = gcnew Panel();
        contentPanel->Location = Point(230, 0);
        contentPanel->Size = Drawing::Size(770, 650);
        contentPanel->BackColor = Color::FromArgb(245, 247, 251);

        titleLabel = gcnew Label();
        titleLabel->Text = "Welcome to Your Homework Tracker";
        titleLabel->Font = gcnew Drawing::Font(
            "Arial", 21, FontStyle::Bold);
        titleLabel->ForeColor = Color::FromArgb(30, 41, 59);
        titleLabel->Location = Point(45, 65);
        titleLabel->Size = Drawing::Size(680, 45);

        Label^ subtitle = gcnew Label();
        subtitle->Text =
            "Manage your assignments and stay on top of your studies.";
        subtitle->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Regular);
        subtitle->ForeColor = Color::FromArgb(100, 116, 139);
        subtitle->Location = Point(47, 115);
        subtitle->AutoSize = true;

        Label^ welcomeLabel = gcnew Label();
        welcomeLabel->Text = "Your workspace is ready.";
        welcomeLabel->Font = gcnew Drawing::Font(
            "Arial", 14, FontStyle::Bold);
        welcomeLabel->ForeColor = Color::FromArgb(37, 99, 235);
        welcomeLabel->Location = Point(47, 210);
        welcomeLabel->AutoSize = true;

        contentPanel->Controls->Add(titleLabel);
        contentPanel->Controls->Add(subtitle);
        contentPanel->Controls->Add(welcomeLabel);

        this->Controls->Add(contentPanel);
        this->Controls->Add(sidebar);
    }


    // Search Assignments
    void SearchAssignments(Object^ sender, EventArgs^ e)
    {
        Form^ searchForm = gcnew Form();

        searchForm->Text = "Search Assignments";
        searchForm->Size = Drawing::Size(850, 520);
        searchForm->StartPosition = FormStartPosition::CenterParent;
        searchForm->BackColor = Color::FromArgb(245, 247, 251);

        // Heading
        Label^ heading = gcnew Label();
        heading->Text = "Search Assignments";
        heading->Font = gcnew Drawing::Font(
            "Arial", 22, FontStyle::Bold);
        heading->ForeColor = Color::FromArgb(30, 41, 59);
        heading->Location = Point(25, 20);
        heading->AutoSize = true;

        // Subtitle
        Label^ subtitle = gcnew Label();
        subtitle->Text = "Search by title, subject, or status.";
        subtitle->Font = gcnew Drawing::Font("Arial", 10);
        subtitle->ForeColor = Color::FromArgb(100, 116, 139);
        subtitle->Location = Point(28, 65);
        subtitle->AutoSize = true;

        // Search input
        searchBox = gcnew TextBox();
        searchBox->Location = Point(25, 105);
        searchBox->Size = Drawing::Size(785, 35);
        searchBox->Font = gcnew Drawing::Font("Arial", 11);

        // Results table
        searchGrid = gcnew DataGridView();
        searchGrid->Location = Point(25, 155);
        searchGrid->Size = Drawing::Size(785, 295);

        searchGrid->ReadOnly = true;
        searchGrid->AllowUserToAddRows = false;
        searchGrid->AllowUserToDeleteRows = false;
        searchGrid->RowHeadersVisible = false;

        searchGrid->AutoSizeColumnsMode =
            DataGridViewAutoSizeColumnsMode::Fill;

        searchGrid->BackgroundColor = Color::White;
        searchGrid->BorderStyle = BorderStyle::None;

        searchGrid->EnableHeadersVisualStyles = false;

        searchGrid->ColumnHeadersDefaultCellStyle->BackColor =
            Color::FromArgb(30, 41, 59);

        searchGrid->ColumnHeadersDefaultCellStyle->ForeColor =
            Color::White;

        searchGrid->ColumnHeadersDefaultCellStyle->Font =
            gcnew Drawing::Font("Arial", 10, FontStyle::Bold);

        searchGrid->ColumnHeadersHeight = 40;

        searchGrid->DefaultCellStyle->Font =
            gcnew Drawing::Font("Arial", 10);

        searchGrid->AlternatingRowsDefaultCellStyle->BackColor =
            Color::FromArgb(248, 250, 252);

        searchGrid->Columns->Add("Title", "Assignment");
        searchGrid->Columns->Add("Subject", "Subject");
        searchGrid->Columns->Add("DueDate", "Due Date");
        searchGrid->Columns->Add("Status", "Status");

        // Update results while typing
        searchBox->TextChanged += gcnew EventHandler(
            this, &TrackerForm::FilterAssignments);

        searchForm->Controls->Add(heading);
        searchForm->Controls->Add(subtitle);
        searchForm->Controls->Add(searchBox);
        searchForm->Controls->Add(searchGrid);

        // Display all assignments initially
        searchGrid->Rows->Clear();

        for each (Assignment ^ assignment in assignments)
        {
            searchGrid->Rows->Add(
                assignment->title,
                assignment->subject,
                assignment->dueDate.ToString("MM/dd/yyyy"),
                assignment->status
            );
        }

        searchForm->ShowDialog(this);
    }

    // Filter search results
    void FilterAssignments(Object^ sender, EventArgs^ e)
    {
        searchGrid->Rows->Clear();

        String^ query = searchBox->Text->Trim()->ToLower();

        for each (Assignment ^ assignment in assignments)
        {
            bool matches =
                assignment->title->ToLower()->Contains(query) ||
                assignment->subject->ToLower()->Contains(query) ||
                assignment->status->ToLower()->Contains(query);

            if (matches)
            {
                searchGrid->Rows->Add(
                    assignment->title,
                    assignment->subject,
                    assignment->dueDate.ToString("MM/dd/yyyy"),
                    assignment->status
                );
            }
        }
    }


    // Delete Assignment
    void DeleteAssignment(Object^ sender, EventArgs^ e)
    {
        if (assignments->Count == 0)
        {
            MessageBox::Show("There are no assignments to delete.");
            return;
        }

        deleteForm = gcnew Form();
        deleteAssignmentBox = gcnew ComboBox();

        deleteForm->Text = "Delete Assignment";
        deleteForm->Size = Drawing::Size(550, 350);
        deleteForm->StartPosition = FormStartPosition::CenterParent;
        deleteForm->BackColor = Color::FromArgb(245, 247, 251);
        deleteForm->MaximizeBox = false;

        // Main panel
        Panel^ mainPanel = gcnew Panel();
        mainPanel->Location = Point(25, 20);
        mainPanel->Size = Drawing::Size(485, 270);
        mainPanel->BackColor = Color::White;

        // Heading
        Label^ heading = gcnew Label();
        heading->Text = "Delete Assignment";
        heading->Font = gcnew Drawing::Font(
            "Arial", 20, FontStyle::Bold);
        heading->ForeColor = Color::FromArgb(220, 38, 38);
        heading->Location = Point(25, 20);
        heading->AutoSize = true;

        // Description
        Label^ description = gcnew Label();
        description->Text = "Select the assignment you want to remove.";
        description->Font = gcnew Drawing::Font("Arial", 9);
        description->ForeColor = Color::FromArgb(100, 116, 139);
        description->Location = Point(27, 60);
        description->AutoSize = true;

        // Assignment selection
        Label^ assignmentLabel = gcnew Label();
        assignmentLabel->Text = "SELECT ASSIGNMENT";
        assignmentLabel->Font = gcnew Drawing::Font(
            "Arial", 9, FontStyle::Bold);
        assignmentLabel->ForeColor = Color::FromArgb(71, 85, 105);
        assignmentLabel->Location = Point(27, 110);
        assignmentLabel->AutoSize = true;

        deleteAssignmentBox->Location = Point(27, 140);
        deleteAssignmentBox->Size = Drawing::Size(420, 35);
        deleteAssignmentBox->Font = gcnew Drawing::Font("Arial", 10);
        deleteAssignmentBox->DropDownStyle = ComboBoxStyle::DropDownList;

        for each (Assignment ^ assignment in assignments)
        {
            deleteAssignmentBox->Items->Add(
                assignment->title + " - " + assignment->subject
            );
        }

        deleteAssignmentBox->SelectedIndex = 0;

        // Delete button
        Button^ confirmButton = gcnew Button();
        confirmButton->Text = "Delete Assignment";
        confirmButton->Location = Point(27, 200);
        confirmButton->Size = Drawing::Size(200, 42);
        confirmButton->BackColor = Color::FromArgb(220, 38, 38);
        confirmButton->ForeColor = Color::White;
        confirmButton->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        confirmButton->FlatStyle = FlatStyle::Flat;
        confirmButton->FlatAppearance->BorderSize = 0;

        // Cancel button
        Button^ cancelButton = gcnew Button();
        cancelButton->Text = "Cancel";
        cancelButton->Location = Point(247, 200);
        cancelButton->Size = Drawing::Size(200, 42);
        cancelButton->BackColor = Color::FromArgb(226, 232, 240);
        cancelButton->ForeColor = Color::FromArgb(51, 65, 85);
        cancelButton->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        cancelButton->FlatStyle = FlatStyle::Flat;
        cancelButton->FlatAppearance->BorderSize = 0;

        // Add controls
        mainPanel->Controls->Add(heading);
        mainPanel->Controls->Add(description);
        mainPanel->Controls->Add(assignmentLabel);
        mainPanel->Controls->Add(deleteAssignmentBox);
        mainPanel->Controls->Add(confirmButton);
        mainPanel->Controls->Add(cancelButton);

        deleteForm->Controls->Add(mainPanel);

        confirmButton->Click += gcnew EventHandler(
            this, &TrackerForm::ConfirmDelete);

        cancelButton->Click += gcnew EventHandler(
            this, &TrackerForm::CancelDelete);

        deleteForm->ShowDialog(this);
    }

    void ConfirmDelete(Object^ sender, EventArgs^ e)
    {

        int index = deleteAssignmentBox->SelectedIndex;

        if (index < 0)
        {
            MessageBox::Show("Please select an assignment to delete.");
            return;
        }

        String^ assignmentName = assignments[index]->title;

        System::Windows::Forms::DialogResult result =
            MessageBox::Show(
                "Are you sure you want to delete \"" +
                assignmentName + "\"?",
                "Confirm Deletion",
                MessageBoxButtons::YesNo,
                MessageBoxIcon::Warning
            );

        if (result == System::Windows::Forms::DialogResult::Yes)
        {
            assignments->RemoveAt(index);

            SaveAssignments();

            MessageBox::Show("Assignment successfully deleted!");

            deleteForm->Close();
        }
    }

    void CancelDelete(Object^ sender, EventArgs^ e)
    {
        deleteForm->Close();
    }

    // Load saved assignments
    void LoadAssignments()
    {
        String^ filePath = Application::StartupPath + "\\assignments.txt";

        if (!File::Exists(filePath))
        {
            return;
        }

        StreamReader^ reader = gcnew StreamReader(filePath);

        try
        {
            while (!reader->EndOfStream)
            {
                String^ line = reader->ReadLine();
                array<String^>^ parts = line->Split('|');

                if (parts->Length == 4)
                {
                    DateTime dueDate = DateTime::Parse(parts[2]);

                    Assignment^ assignment = gcnew Assignment(
                        parts[0],
                        parts[1],
                        dueDate
                    );

                    assignment->status = parts[3];

                    assignments->Add(assignment);
                }
            }
        }
        catch (Exception^)
        {
            MessageBox::Show("There was a problem loading assignments.");
        }

        delete reader;
    }

    // Save assignments to file
    void SaveAssignments()
    {
        String^ filePath = Application::StartupPath + "\\assignments.txt";

        StreamWriter^ writer = gcnew StreamWriter(filePath);

        try
        {
            for each (Assignment ^ assignment in assignments)
            {
                writer->WriteLine(
                    assignment->title->Replace("|", "/") + "|" +
                    assignment->subject->Replace("|", "/") + "|" +
                    assignment->dueDate.ToString("MM/dd/yyyy") + "|" +
                    assignment->status
                );
            }
        }
        finally
        {
            delete writer;
        }
    }

    // Add an assignment
    void AddAssignment(Object^ sender, EventArgs^ e)
    {
        AddAssignmentForm^ form = gcnew AddAssignmentForm();

        if (form->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
        {
            assignments->Add(form->CreatedAssignment);

            MessageBox::Show(
                "Assignment successfully added!");
        }
    }


    // Modern View Assignments
    void ViewAssignments(Object^ sender, EventArgs^ e)
    {
        if (assignments->Count == 0)
        {
            MessageBox::Show("No assignments have been added yet.");
            return;
        }

        Form^ viewForm = gcnew Form();

        viewForm->Text = "Your Assignments";
        viewForm->Size = Drawing::Size(850, 520);
        viewForm->StartPosition = FormStartPosition::CenterParent;
        viewForm->BackColor = Color::FromArgb(245, 247, 251);

        // Heading
        Label^ heading = gcnew Label();
        heading->Text = "Your Assignments";
        heading->Font = gcnew Drawing::Font(
            "Arial", 22, FontStyle::Bold);
        heading->ForeColor = Color::FromArgb(30, 41, 59);
        heading->Location = Point(25, 20);
        heading->AutoSize = true;

        // Subtitle
        Label^ subtitle = gcnew Label();
        subtitle->Text = "View and keep track of your schoolwork.";
        subtitle->Font = gcnew Drawing::Font("Arial", 10);
        subtitle->ForeColor = Color::FromArgb(100, 116, 139);
        subtitle->Location = Point(28, 65);
        subtitle->AutoSize = true;

        // Table
        DataGridView^ grid = gcnew DataGridView();

        grid->Location = Point(25, 110);
        grid->Size = Drawing::Size(785, 340);

        grid->ReadOnly = true;
        grid->AllowUserToAddRows = false;
        grid->AllowUserToDeleteRows = false;
        grid->AllowUserToResizeRows = false;
        grid->RowHeadersVisible = false;

        grid->AutoSizeColumnsMode =
            DataGridViewAutoSizeColumnsMode::Fill;

        grid->BackgroundColor = Color::White;
        grid->BorderStyle = BorderStyle::None;

        grid->CellBorderStyle =
            DataGridViewCellBorderStyle::SingleHorizontal;

        grid->GridColor = Color::FromArgb(226, 232, 240);

        grid->EnableHeadersVisualStyles = false;

        // Header styling
        grid->ColumnHeadersDefaultCellStyle->BackColor =
            Color::FromArgb(30, 41, 59);

        grid->ColumnHeadersDefaultCellStyle->ForeColor =
            Color::White;

        grid->ColumnHeadersDefaultCellStyle->Font =
            gcnew Drawing::Font("Arial", 10, FontStyle::Bold);

        grid->ColumnHeadersHeight = 45;

        // Row styling
        grid->DefaultCellStyle->Font =
            gcnew Drawing::Font("Arial", 10);

        grid->DefaultCellStyle->ForeColor =
            Color::FromArgb(51, 65, 85);

        grid->DefaultCellStyle->BackColor = Color::White;

        grid->DefaultCellStyle->SelectionBackColor =
            Color::FromArgb(219, 234, 254);

        grid->DefaultCellStyle->SelectionForeColor =
            Color::FromArgb(30, 41, 59);

        grid->DefaultCellStyle->Padding =
            Windows::Forms::Padding(10, 5, 10, 5);

        grid->AlternatingRowsDefaultCellStyle->BackColor =
            Color::FromArgb(248, 250, 252);

        grid->RowTemplate->Height = 42;

        // Add columns
        grid->Columns->Add("Title", "Assignment");
        grid->Columns->Add("Subject", "Subject");
        grid->Columns->Add("DueDate", "Due Date");
        grid->Columns->Add("Status", "Status");

        // Add assignment information
        for each (Assignment ^ assignment in assignments)
        {
            int rowIndex = grid->Rows->Add(
                assignment->title,
                assignment->subject,
                assignment->dueDate.ToString("MM/dd/yyyy"),
                assignment->status
            );

            // Color completed and incomplete statuses
            DataGridViewCell^ statusCell =
                grid->Rows[rowIndex]->Cells["Status"];

            if (assignment->status == "Completed")
            {
                statusCell->Style->ForeColor =
                    Color::FromArgb(22, 163, 74);
            }
            else
            {
                statusCell->Style->ForeColor =
                    Color::FromArgb(217, 119, 6);
            }

            statusCell->Style->Font =
                gcnew Drawing::Font("Arial", 9, FontStyle::Bold);
        }

        // Add controls
        viewForm->Controls->Add(heading);
        viewForm->Controls->Add(subtitle);
        viewForm->Controls->Add(grid);

        viewForm->ShowDialog(this);
    }



    // Modern Dashboard
    void ShowDashboard(Object^ sender, EventArgs^ e)
    {
        int total = assignments->Count;
        int completed = 0;
        int incomplete = 0;
        int overdue = 0;
        int dueSoon = 0;

        DateTime today = DateTime::Today;
        DateTime nextWeek = today.AddDays(7);

        for each (Assignment ^ assignment in assignments)
        {
            if (assignment->status == "Completed")
            {
                completed++;
            }
            else
            {
                incomplete++;

                if (assignment->dueDate.Date < today)
                    overdue++;
                else if (assignment->dueDate.Date <= nextWeek)
                    dueSoon++;
            }
        }

        int percentage = 0;

        if (total > 0)
            percentage = (completed * 100) / total;

        Form^ dashboardForm = gcnew Form();

        dashboardForm->Text = "Homework Dashboard";
        dashboardForm->Size = Drawing::Size(800, 580);
        dashboardForm->StartPosition = FormStartPosition::CenterParent;
        dashboardForm->BackColor = Color::FromArgb(245, 247, 251);

        // Dashboard heading
        Label^ heading = gcnew Label();
        heading->Text = "Dashboard";
        heading->Font = gcnew Drawing::Font(
            "Arial", 24, FontStyle::Bold);
        heading->ForeColor = Color::FromArgb(30, 41, 59);
        heading->Location = Point(30, 25);
        heading->AutoSize = true;

        Label^ subtitle = gcnew Label();
        subtitle->Text = "Here's an overview of your schoolwork.";
        subtitle->Font = gcnew Drawing::Font(
            "Arial", 10);
        subtitle->ForeColor = Color::FromArgb(100, 116, 139);
        subtitle->Location = Point(33, 70);
        subtitle->AutoSize = true;

        // Total assignments card
        Panel^ totalCard = gcnew Panel();
        totalCard->Location = Point(30, 120);
        totalCard->Size = Drawing::Size(340, 125);
        totalCard->BackColor = Color::White;

        Label^ totalTitle = gcnew Label();
        totalTitle->Text = "TOTAL ASSIGNMENTS";
        totalTitle->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        totalTitle->ForeColor = Color::FromArgb(100, 116, 139);
        totalTitle->Location = Point(20, 20);
        totalTitle->AutoSize = true;

        Label^ totalNumber = gcnew Label();
        totalNumber->Text = total.ToString();
        totalNumber->Font = gcnew Drawing::Font(
            "Arial", 28, FontStyle::Bold);
        totalNumber->ForeColor = Color::FromArgb(37, 99, 235);
        totalNumber->Location = Point(20, 52);
        totalNumber->AutoSize = true;

        totalCard->Controls->Add(totalTitle);
        totalCard->Controls->Add(totalNumber);

        // Completed assignments card
        Panel^ completedCard = gcnew Panel();
        completedCard->Location = Point(395, 120);
        completedCard->Size = Drawing::Size(340, 125);
        completedCard->BackColor = Color::White;

        Label^ completedTitle = gcnew Label();
        completedTitle->Text = "COMPLETED";
        completedTitle->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        completedTitle->ForeColor = Color::FromArgb(100, 116, 139);
        completedTitle->Location = Point(20, 20);
        completedTitle->AutoSize = true;

        Label^ completedNumber = gcnew Label();
        completedNumber->Text = completed.ToString();
        completedNumber->Font = gcnew Drawing::Font(
            "Arial", 28, FontStyle::Bold);
        completedNumber->ForeColor = Color::FromArgb(22, 163, 74);
        completedNumber->Location = Point(20, 52);
        completedNumber->AutoSize = true;

        completedCard->Controls->Add(completedTitle);
        completedCard->Controls->Add(completedNumber);

        // Incomplete assignments card
        Panel^ incompleteCard = gcnew Panel();
        incompleteCard->Location = Point(30, 270);
        incompleteCard->Size = Drawing::Size(340, 125);
        incompleteCard->BackColor = Color::White;

        Label^ incompleteTitle = gcnew Label();
        incompleteTitle->Text = "INCOMPLETE";
        incompleteTitle->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        incompleteTitle->ForeColor = Color::FromArgb(100, 116, 139);
        incompleteTitle->Location = Point(20, 20);
        incompleteTitle->AutoSize = true;

        Label^ incompleteNumber = gcnew Label();
        incompleteNumber->Text = incomplete.ToString();
        incompleteNumber->Font = gcnew Drawing::Font(
            "Arial", 28, FontStyle::Bold);
        incompleteNumber->ForeColor = Color::FromArgb(217, 119, 6);
        incompleteNumber->Location = Point(20, 52);
        incompleteNumber->AutoSize = true;

        incompleteCard->Controls->Add(incompleteTitle);
        incompleteCard->Controls->Add(incompleteNumber);

        // Overdue assignments card
        Panel^ overdueCard = gcnew Panel();
        overdueCard->Location = Point(395, 270);
        overdueCard->Size = Drawing::Size(340, 125);
        overdueCard->BackColor = Color::White;

        Label^ overdueTitle = gcnew Label();
        overdueTitle->Text = "OVERDUE";
        overdueTitle->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        overdueTitle->ForeColor = Color::FromArgb(100, 116, 139);
        overdueTitle->Location = Point(20, 20);
        overdueTitle->AutoSize = true;

        Label^ overdueNumber = gcnew Label();
        overdueNumber->Text = overdue.ToString();
        overdueNumber->Font = gcnew Drawing::Font(
            "Arial", 28, FontStyle::Bold);
        overdueNumber->ForeColor = Color::FromArgb(220, 38, 38);
        overdueNumber->Location = Point(20, 52);
        overdueNumber->AutoSize = true;

        overdueCard->Controls->Add(overdueTitle);
        overdueCard->Controls->Add(overdueNumber);

        // Progress section
        Panel^ progressCard = gcnew Panel();
        progressCard->Location = Point(30, 420);
        progressCard->Size = Drawing::Size(705, 100);
        progressCard->BackColor = Color::White;

        Label^ progressTitle = gcnew Label();
        progressTitle->Text = "OVERALL COMPLETION";
        progressTitle->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        progressTitle->ForeColor = Color::FromArgb(100, 116, 139);
        progressTitle->Location = Point(20, 15);
        progressTitle->AutoSize = true;

        Label^ progressNumber = gcnew Label();
        progressNumber->Text = percentage.ToString() + "%";
        progressNumber->Font = gcnew Drawing::Font(
            "Arial", 14, FontStyle::Bold);
        progressNumber->ForeColor = Color::FromArgb(37, 99, 235);
        progressNumber->Location = Point(630, 12);
        progressNumber->AutoSize = true;

        ProgressBar^ progressBar = gcnew ProgressBar();
        progressBar->Location = Point(20, 52);
        progressBar->Size = Drawing::Size(665, 22);
        progressBar->Maximum = 100;
        progressBar->Value = percentage;

        progressCard->Controls->Add(progressTitle);
        progressCard->Controls->Add(progressNumber);
        progressCard->Controls->Add(progressBar);

        // Add everything to dashboard
        dashboardForm->Controls->Add(heading);
        dashboardForm->Controls->Add(subtitle);
        dashboardForm->Controls->Add(totalCard);
        dashboardForm->Controls->Add(completedCard);
        dashboardForm->Controls->Add(incompleteCard);
        dashboardForm->Controls->Add(overdueCard);
        dashboardForm->Controls->Add(progressCard);

        dashboardForm->ShowDialog(this);
    }



    // Modern Update Assignment Status
    void UpdateStatus(Object^ sender, EventArgs^ e)
    {
        if (assignments->Count == 0)
        {
            MessageBox::Show("There are no assignments to update.");
            return;
        }

        updateForm = gcnew Form();
        updateAssignmentBox = gcnew ComboBox();
        updateStatusBox = gcnew ComboBox();

        updateForm->Text = "Update Assignment Status";
        updateForm->Size = Drawing::Size(550, 430);
        updateForm->StartPosition = FormStartPosition::CenterParent;
        updateForm->BackColor = Color::FromArgb(245, 247, 251);
        updateForm->MaximizeBox = false;

        // Main white panel
        Panel^ mainPanel = gcnew Panel();
        mainPanel->Location = Point(25, 20);
        mainPanel->Size = Drawing::Size(485, 350);
        mainPanel->BackColor = Color::White;

        // Heading
        Label^ heading = gcnew Label();
        heading->Text = "Update Assignment";
        heading->Font = gcnew Drawing::Font(
            "Arial", 20, FontStyle::Bold);
        heading->ForeColor = Color::FromArgb(30, 41, 59);
        heading->Location = Point(25, 20);
        heading->AutoSize = true;

        // Subtitle
        Label^ subtitle = gcnew Label();
        subtitle->Text = "Change the completion status of your schoolwork.";
        subtitle->Font = gcnew Drawing::Font("Arial", 9);
        subtitle->ForeColor = Color::FromArgb(100, 116, 139);
        subtitle->Location = Point(27, 60);
        subtitle->AutoSize = true;

        // Assignment selection
        Label^ assignmentLabel = gcnew Label();
        assignmentLabel->Text = "SELECT ASSIGNMENT";
        assignmentLabel->Font = gcnew Drawing::Font(
            "Arial", 9, FontStyle::Bold);
        assignmentLabel->ForeColor = Color::FromArgb(71, 85, 105);
        assignmentLabel->Location = Point(27, 115);
        assignmentLabel->AutoSize = true;

        ComboBox^ assignmentBox = gcnew ComboBox();
        assignmentBox->Location = Point(27, 140);
        assignmentBox->Size = Drawing::Size(420, 35);
        assignmentBox->Font = gcnew Drawing::Font("Arial", 10);
        assignmentBox->DropDownStyle = ComboBoxStyle::DropDownList;

        for each (Assignment ^ assignment in assignments)
        {
            assignmentBox->Items->Add(
                assignment->title + " - " + assignment->subject
            );
        }

        assignmentBox->SelectedIndex = 0;

        // Status selection
        Label^ statusLabel = gcnew Label();
        statusLabel->Text = "SELECT NEW STATUS";
        statusLabel->Font = gcnew Drawing::Font(
            "Arial", 9, FontStyle::Bold);
        statusLabel->ForeColor = Color::FromArgb(71, 85, 105);
        statusLabel->Location = Point(27, 195);
        statusLabel->AutoSize = true;

        ComboBox^ statusBox = gcnew ComboBox();
        statusBox->Location = Point(27, 220);
        statusBox->Size = Drawing::Size(420, 35);
        statusBox->Font = gcnew Drawing::Font("Arial", 10);
        statusBox->DropDownStyle = ComboBoxStyle::DropDownList;

        statusBox->Items->Add("Not Completed");
        statusBox->Items->Add("Completed");

        // Show the current status of the first assignment
        if (assignments[0]->status == "Completed")
            statusBox->SelectedIndex = 1;
        else
            statusBox->SelectedIndex = 0;

        // Save button
        Button^ saveButton = gcnew Button();
        saveButton->Text = "Save Changes";
        saveButton->Location = Point(27, 285);
        saveButton->Size = Drawing::Size(200, 42);
        saveButton->BackColor = Color::FromArgb(37, 99, 235);
        saveButton->ForeColor = Color::White;
        saveButton->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        saveButton->FlatStyle = FlatStyle::Flat;
        saveButton->FlatAppearance->BorderSize = 0;
        saveButton->DialogResult =
            System::Windows::Forms::DialogResult::OK;

        // Cancel button
        Button^ cancelButton = gcnew Button();
        cancelButton->Text = "Cancel";
        cancelButton->Location = Point(247, 285);
        cancelButton->Size = Drawing::Size(200, 42);
        cancelButton->BackColor = Color::FromArgb(226, 232, 240);
        cancelButton->ForeColor = Color::FromArgb(51, 65, 85);
        cancelButton->Font = gcnew Drawing::Font(
            "Arial", 10, FontStyle::Bold);
        cancelButton->FlatStyle = FlatStyle::Flat;
        cancelButton->FlatAppearance->BorderSize = 0;
        cancelButton->DialogResult =
            System::Windows::Forms::DialogResult::Cancel;

        // Add controls to panel
        mainPanel->Controls->Add(heading);
        mainPanel->Controls->Add(subtitle);
        mainPanel->Controls->Add(assignmentLabel);
        mainPanel->Controls->Add(assignmentBox);
        mainPanel->Controls->Add(statusLabel);
        mainPanel->Controls->Add(statusBox);
        mainPanel->Controls->Add(saveButton);
        mainPanel->Controls->Add(cancelButton);

        updateForm->Controls->Add(mainPanel);

        updateForm->AcceptButton = saveButton;
        updateForm->CancelButton = cancelButton;

        // Display window
        if (updateForm->ShowDialog(this) ==
            System::Windows::Forms::DialogResult::OK)
        {
            int index = assignmentBox->SelectedIndex;

            assignments[index]->status =
                statusBox->SelectedItem->ToString();

            // Save changes immediately
            SaveAssignments();

            MessageBox::Show(
                "Assignment status successfully updated!");
        }
    }



    // Modern Upcoming Deadlines
    void UpcomingDeadlines(Object^ sender, EventArgs^ e)
    {
        Form^ deadlineForm = gcnew Form();

        deadlineForm->Text = "Upcoming Deadlines";
        deadlineForm->Size = Drawing::Size(850, 520);
        deadlineForm->StartPosition = FormStartPosition::CenterParent;
        deadlineForm->BackColor = Color::FromArgb(245, 247, 251);

        // Heading
        Label^ heading = gcnew Label();
        heading->Text = "Upcoming Deadlines";
        heading->Font = gcnew Drawing::Font(
            "Arial", 22, FontStyle::Bold);
        heading->ForeColor = Color::FromArgb(30, 41, 59);
        heading->Location = Point(25, 20);
        heading->AutoSize = true;

        // Subtitle
        Label^ subtitle = gcnew Label();
        subtitle->Text = "Keep track of assignments that need your attention.";
        subtitle->Font = gcnew Drawing::Font("Arial", 10);
        subtitle->ForeColor = Color::FromArgb(100, 116, 139);
        subtitle->Location = Point(28, 65);
        subtitle->AutoSize = true;

        // Assignment table
        DataGridView^ grid = gcnew DataGridView();

        grid->Location = Point(25, 110);
        grid->Size = Drawing::Size(785, 340);

        grid->ReadOnly = true;
        grid->AllowUserToAddRows = false;
        grid->AllowUserToDeleteRows = false;
        grid->AllowUserToResizeRows = false;
        grid->RowHeadersVisible = false;

        grid->AutoSizeColumnsMode =
            DataGridViewAutoSizeColumnsMode::Fill;

        grid->BackgroundColor = Color::White;
        grid->BorderStyle = BorderStyle::None;

        grid->CellBorderStyle =
            DataGridViewCellBorderStyle::SingleHorizontal;

        grid->GridColor = Color::FromArgb(226, 232, 240);

        grid->EnableHeadersVisualStyles = false;

        // Header styling
        grid->ColumnHeadersDefaultCellStyle->BackColor =
            Color::FromArgb(30, 41, 59);

        grid->ColumnHeadersDefaultCellStyle->ForeColor =
            Color::White;

        grid->ColumnHeadersDefaultCellStyle->Font =
            gcnew Drawing::Font("Arial", 10, FontStyle::Bold);

        grid->ColumnHeadersHeight = 45;

        // Row styling
        grid->DefaultCellStyle->Font =
            gcnew Drawing::Font("Arial", 10);

        grid->DefaultCellStyle->ForeColor =
            Color::FromArgb(51, 65, 85);

        grid->DefaultCellStyle->BackColor = Color::White;

        grid->DefaultCellStyle->SelectionBackColor =
            Color::FromArgb(219, 234, 254);

        grid->DefaultCellStyle->SelectionForeColor =
            Color::FromArgb(30, 41, 59);

        grid->DefaultCellStyle->Padding =
            Windows::Forms::Padding(10, 5, 10, 5);

        grid->AlternatingRowsDefaultCellStyle->BackColor =
            Color::FromArgb(248, 250, 252);

        grid->RowTemplate->Height = 42;

        // Add columns
        grid->Columns->Add("Title", "Assignment");
        grid->Columns->Add("Subject", "Subject");
        grid->Columns->Add("DueDate", "Due Date");
        grid->Columns->Add("DaysLeft", "Days Remaining");

        int activeCount = 0;

        DateTime today = DateTime::Today;

        // Add assignments
        for each (Assignment ^ assignment in assignments)
        {
            if (assignment->status != "Completed")
            {
                int daysLeft =
                    (assignment->dueDate.Date - today).Days;

                int rowIndex = grid->Rows->Add(
                    assignment->title,
                    assignment->subject,
                    assignment->dueDate.ToString("MM/dd/yyyy"),
                    daysLeft < 0
                    ? (-daysLeft).ToString() + " days overdue"
                    : daysLeft == 0
                    ? "Due Today"
                    : daysLeft.ToString() + " days left"
                );

                DataGridViewCell^ daysCell =
                    grid->Rows[rowIndex]->Cells["DaysLeft"];

                if (daysLeft < 0)
                {
                    daysCell->Style->ForeColor =
                        Color::FromArgb(220, 38, 38);
                }
                else if (daysLeft <= 3)
                {
                    daysCell->Style->ForeColor =
                        Color::FromArgb(217, 119, 6);
                }
                else
                {
                    daysCell->Style->ForeColor =
                        Color::FromArgb(22, 163, 74);
                }

                daysCell->Style->Font =
                    gcnew Drawing::Font(
                        "Arial", 9, FontStyle::Bold);

                activeCount++;
            }
        }

        // Empty message
        if (activeCount == 0)
        {
            MessageBox::Show(
                "You have no incomplete assignments!");
            return;
        }

        // Add controls
        deadlineForm->Controls->Add(heading);
        deadlineForm->Controls->Add(subtitle);
        deadlineForm->Controls->Add(grid);

        deadlineForm->ShowDialog(this);
    }


    void ExitApplication(Object^ sender, EventArgs^ e)
    {
        SaveAssignments();

        MessageBox::Show("Assignments saved successfully!");

        Application::Exit();
    }
};

// Main function
[STAThreadAttribute]

int main(array<String^>^ args)
{
    Application::EnableVisualStyles();

    Application::SetCompatibleTextRenderingDefault(false);

    Application::Run(gcnew TrackerForm());

    return 0;
}