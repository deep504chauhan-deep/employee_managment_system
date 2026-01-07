#include<iostream>
#include<conio.h>
#include<string>
#include<stdio.h>
#include<stdlib.h>
#include<cstdlib>
#include<fstream>
#include<windows.h>
using namespace std;
// Global variable to track user role
string current_role = "";
// ============================================================================
// CLASS DEFINITION
// ============================================================================
class emp
{
	private:
		int emp_id,sal,group_id,leaves;
		string name,address,email,phone,department,project;
	public:
	
	// Validation functions
		bool validate_email(string email);
		bool validate_phone(string phone);
		
	//Main Menu	
		void menu();
	// Employee management functions
		void insert();
		void display();
		void search();
		void search_by_name();
		void search_by_department();
		void modify();
		void del();
	// Group management functions
		void group();
		void search_group();
		void show_group();
	// Reports and assignments
		void salary_report();
		void project_assignment();
	// Leave management
		void update_leaves();
		void Leaves_status();
	// Attendance management
		void mark_attendance();
		void view_attendance();
		void change_password();
};
// ============================================================================
// VALIDATION FUNCTIONS
// ============================================================================
// Email Validation Function
bool emp::validate_email(string email)
{
	int at_pos = -1;
	int dot_pos = -1;
	
	// Check minimum length
	if(email.length() < 5)
		return false;
	
	// Find @ symbol position
	for(int i = 0; i < email.length(); i++)
	{
		if(email[i] == '@')
		{
			if(at_pos != -1) // Multiple @ symbols
				return false;
			at_pos = i;
		}
	}
	
	// @ must exist and not be at start or end
	if(at_pos <= 0 || at_pos >= email.length() - 1)
		return false;
	
	// Find dot after @
	for(int i = at_pos + 1; i < email.length(); i++)
	{
		if(email[i] == '.')
		{
			dot_pos = i;
			break;
		}
	}
	
	// Dot must exist after @ and have at least 2 chars after it
	if(dot_pos == -1 || dot_pos >= email.length() - 2)
		return false;
	
	// Dot must be at least 2 positions after @
	if(dot_pos - at_pos < 2)
		return false;
	
	return true;
}

// Phone Validation Function (10 digits)
bool emp::validate_phone(string phone)
{
	// Check if phone number has exactly 10 digits
	if(phone.length() != 10)
		return false;
	
	// Check if all characters are digits
	for(int i = 0; i < phone.length(); i++)
	{
		if(!isdigit(phone[i]))
			return false;
	}
	return true;
}

				
// Login Function	
	void login()
	{
	  	p:
	  	system("cls");
	  	char ch;
		string user,pass;
		string admin_user = "Admin";
		string admin_pass = "admin@12";
		string user_user = "User";
		string user_pass = "user@123";
		fstream admin_file, user_file;
		
		// Try to read stored admin credentials from file
		admin_file.open("admin.txt", ios::in);
		if (admin_file)
		{
			admin_file >> admin_user >> admin_pass;
			admin_file.close();
		}
		
		// Try to read stored user credentials from file
		user_file.open("user.txt", ios::in);
		if (user_file)
		{
			user_file >> user_user >> user_pass;
			user_file.close();
		}
	
			cout<<"\n\n\n\n\n";
			cout<<"\t\t\t=================================================";
			cout<<"\n\n\t\t\t\t          Login Process";
			cout<<"\n\n\t\t\t=================================================";
		  	cout << "\n\n\n Enter User Name (Admin/User):";
		  	cin>>user;
		  	cout<<"\n\n Enter Password :";
		  	pass = "";
		  	
		  	// Dynamic password length based on role
			int pass_length = 8;
			if (user == "User" || user == "user")
			pass_length = 8;
		
		  	for(int i=1;i<=pass_length;i++)
		  	{
		  		ch = getch();
				pass += ch;
				cout<<"*";	
			}
			
			// Check Admin login
			if (user == admin_user && pass == admin_pass)
			{
				current_role = "Admin";
				cout << "\n\n\n\t\t\tWelcome Admin! Login Successfully...";
				cout << "\n\n\n\t\t\t\tLoading";
				for (int i = 1; i <= 8; i++)
				{
					Sleep(500);
					cout << ".";
				}
			}
			
			// Check User login
			else if (user == user_user && pass == user_pass)
			{
				current_role = "User";
				cout << "\n\n\n\t\t\tWelcome User! Login Successfully...";
				cout << "\n\n\n\t\t\t\tLoading";
				for (int i = 1; i <= 8; i++)
				{
					Sleep(500);
					cout << ".";
				}
			}
			else
			{
				cout << "\n\n\n Invalid Username or Password!";
				cout << "\n\n Press any key to try again...";
				getch();
				goto p;
			}
	}
	
// Main Menu Function
	void emp::menu()
	{
			p:
			system("cls");
			int x;
			cout << "\n\n\t\tControl Panel";
	        cout << "\n 2. Display Record";
	        cout << "\n 3. Search Record by ID";
	        cout << "\n 4. Search Record by Name";
	        cout << "\n 5. Search Record by Department";
	        
		// Admin-only options
	if (current_role == "Admin")
	{
			cout << "\n 1. Insert Record";
			cout << "\n 6. Modify Record";
	        cout << "\n 7. Delete Record";
	        cout << "\n 8. Group Record";
	        cout << "\n 9. Search Group Record";
	        cout << "\n 10. Show All Groups";
	        cout << "\n 11. Salary Report (with Bonus)";
	        cout << "\n 12. Project Assignment";
		    cout << "\n 13. Upadted Leaves";
		    cout << "\n 15. Mark Attendance";
	}
		    cout << "\n 14. Leaves status";
		    cout << "\n 16. View Attendance";
			cout << "\n 17. Change Password";
			cout << "\n 18. Exit";
	        cout<<"\n\n Your Choice :";
			cin>>x;
			
		switch(x)
		{
			case 1:
			if (current_role == "Admin")	
				insert();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			}
				break;
			case 2:
				display();
				break;
			case 3:
				search();
				break;
			case 4:
				search_by_name();
				break;
			case 5:
				search_by_department();
				break;
			case 6:
			if (current_role == "Admin")
				modify();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			}
				break;
			case 7:
			if (current_role == "Admin")
				del();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			}	
				break;
			case 8:
			if (current_role == "Admin")
				group();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			}
				break;	
			case 9:
			if (current_role == "Admin")
				search_group();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			}	
				break;
			case 10:
			if (current_role == "Admin")
				show_group();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			}
				break;
        	case 11:
			if (current_role == "Admin")
				salary_report();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			}
			 	break;
        	case 12: 
			if (current_role == "Admin")
				project_assignment();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			} 
				break;
        	case 13: 
			if (current_role == "Admin")
				update_leaves();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			}	 
				break;
			case 14:
				Leaves_status();	
				break;
			case 15: 
			if (current_role == "Admin")
				mark_attendance();
			else
			{
				cout << "\n\n Access Denied! Admin only.";
				getch();
			}	
				break;
			case 16: 
				view_attendance(); 
				break;
			case 17:
    			change_password();
    			break;
			case 18:
				exit(0);
			default:
				cout<<"\n\n Invalid Value...Please Try Again...!";
			}
		
		getch();
		goto p; 
	}
	// Insert Employee Record
void emp::insert()
{
    system("cls");
    int test_id, found = 0;
    fstream file, file1;
    int cl = 0, sl = 0, pl = 0, total_leaves = 0;

    cout << "\n\n\t\t\tInsert Record";
    cout << "\n\n\n Employee ID :";
    cin >> emp_id;
    cout << "\n\n\t\tEmployee Name :";
    cin >> name;
    cout << "\n\n Employee Salary :";
    cin >> sal;
    cout << "\n\n\t\tEmployee Address :";
    cin >> address;
    
    // Email validation
	do {
		cout << "\n\n\t\tEmployee Email (e.g., user@domain.com) :";
		cin >> email;
		if(!validate_email(email))
			cout << "\n\t\tInvalid Email! Please enter a valid email address.";
	} while(!validate_email(email));
	
	// Phone validation
	do {
		cout << "\n\n\t\tEmployee Phone (10 digits) :";
		cin >> phone;
		if(!validate_phone(phone))
			cout << "\n\t\tInvalid Phone! Please enter a 10-digit number.";
	} while(!validate_phone(phone));
	
    cout << "\n\n\t\tEmployee Department :";
    cin >> department;
    cout << "\n\n Employee Group ID :";
    cin >> group_id;

    // Initialize leave counts
    cout << "\n\n Enter Casual Leaves (CL) Taken :";
    cin >> cl;
    cout << "\n Enter Sick Leaves (SL) Taken :";
    cin >> sl;
    cout << "\n Enter Paid Leaves (PL) Taken :";
    cin >> pl;

    total_leaves = cl + sl + pl;

    cout << "\n\n\t\t Employee Project Assigned:";
    cin >> project;

    // Employee File
    file.open("emp.txt", ios::out | ios::app);
    file << emp_id << " " << name << " " << sal << " " << address << " " << email << " " << phone << " "
         << department << " " << group_id << " " << total_leaves << " " << cl << " " << sl << " " << pl << " " << project << "\n";
    file.close();

    // Group File
    file1.open("group.txt", ios::out | ios::app);
    file1 << group_id << " " << emp_id << " " << sal << "\n";
    file1.close();

    cout << "\n\n\n\t\tNew Record Inserted Successfully...";
}

// Display Employee Records
void emp::display()
{
    system("cls");
    fstream file;
    int total_leaves, cl, sl, pl;
    cout << "\n\n\t\t\tDisplay Record";
    file.open("emp.txt", ios::in);
    if (!file)
    {
        cout << "\n\n File Opening Error...";
        getch();
        menu();
        return;
    }

    while (file >> emp_id >> name >> sal >> address >> email >> phone >> department >> group_id >> total_leaves >> cl >> sl >> pl >> project)
    {
        cout << "\n\n\n\n Employee ID : " << emp_id;
        cout << "\n\n\t\tEmployee Name : " << name;
        cout << "\n\n Employee Salary : " << sal;
        cout << "\n\n\t\tEmployee Address : " << address;
        cout << "\n\n\t\tEmployee Email : " << email;
        cout << "\n\n\t\tEmployee Phone : " << phone;
        cout << "\n\n\t\tEmployee Department : " << department;
        cout << "\n\n Group ID : " << group_id;
        cout << "\n\n\t\tTotal Leaves Taken : " << total_leaves;
        cout << "\n\t\t   CL : " << cl << "  SL : " << sl << "  PL : " << pl;
        cout << "\n\n\t\tEmployee Project : " << project;
    }
    file.close();
}

// Search by ID
	void emp::search()
	{
		system("cls");
		fstream file;
		int	emp_idd,found=0;
		int cl,sl,pl;
		cout<<"\n\n\t\t\tSearch Record";
		file.open("emp.txt",ios::in);
		if(!file)
		{
			cout<<"\n\n File Openning Error...";
			getch();
			menu();
		}
		cout<<"\n\n Employee ID For Search :";
		cin>>emp_idd;
		while(file>>emp_id>>name>>sal>>address>>email>>phone>>department>>group_id>>leaves>>cl>>sl>>pl>>project)
		{
			if(emp_idd == emp_id)
			{
			system("cls");
			cout<<"\n\n\n\n Employee ID :"<<emp_id;
			cout<<"\n\n\t\tEmployee Name :"<<name;
			cout<<"\n\n Employee Salary :"<<sal;
			cout<<"\n\n\t\tEmployee Address :"<<address;
			cout<<"\n\n\t\tEmployee Email :"<<email;
			cout<<"\n\n\t\tEmployee Phone :"<<phone;
			cout<<"\n\n\t\tEmployee Department :"<<department;
			cout<<"\n\n Group ID :"<<group_id;
			cout<<"\n\n\t\tEmployee Leaves Taken :"<<leaves;
			cout << "\n\t\t   CL : " << cl << "  SL : " << sl << "  PL : " << pl;
			cout<<"\n\n\t\tEmployee Project :"<<project;
			found++;
			break;
			}
			
		}
		file.close();
		if(found == 0)
		cout<<"\n\n Employee ID Can't Found...";
	}

// Search by Name
void emp::search_by_name()
{
    system("cls");
    fstream file;
    string search_name;
    int found = 0;
    int cl,sl,pl,leaves;

    cout << "\n\n\t\t\tSearch by Employee Name";
    file.open("emp.txt", ios::in);

    if (!file)
    {
        cout << "\n\n File Opening Error...";
        getch();
        menu();
        return;
    }

    cout << "\n\n Enter Employee Name to Search: ";
    cin.ignore(); 
    getline(cin, search_name); 

    cout << "\n\nSearch Results:\n";
    cout << "---------------------------------------------------\n";

    while (file >> emp_id >> name >> sal >> address >> email >> phone >> department >> group_id >> leaves >> cl >> sl >> pl >> project)
    {
        if (name == search_name)
        {
            cout << "\n Employee ID : " << emp_id;
            cout << "\n Employee Name : " << name;
            cout << "\n Employee Salary : " << sal;
            cout << "\n Employee Address : " << address;
            cout << "\n Employee Email : " << email;
            cout << "\n Employee Phone : " << phone;
            cout << "\n Employee Department : " << department;
            cout << "\n Group ID : " << group_id;
            cout << "\n Total Leaves : " << leaves;
            cout << "\n CL : " << cl << "  SL : " << sl << "  PL : " << pl;
            cout << "\n Employee Project : " << project;
            cout << "\n---------------------------------------------------\n";
            found++;
        }
    }

    file.close();

    if (found == 0)
        cout << "\n\n Employee Name Not Found!";
    
    getch();
}
		
// Search by Department
	void emp::search_by_department()
	{
		system("cls");
		fstream file;
		string dept;
		int found=0;
		int cl,sl,pl;
		cout<<"\n\n\t\t\tSearch by Employee Department";
		file.open("emp.txt",ios::in);
		if(!file)
		{
			cout<<"\n\n File Openning Error...";
			getch();
			menu();
		}
		cout<<"\n\n Search by Employee Department :";
		cin>>dept;
		while(file>>emp_id>>name>>sal>>address>>email>>phone>>department>>group_id>>leaves>>cl>>sl>>pl>>project)
		{
			if(department == dept)
			{
			system("cls");
			cout<<"\n\n\n\n Employee ID :"<<emp_id;
			cout<<"\n\n\t\tEmployee Name :"<<name;
			cout<<"\n\n Employee Salary :"<<sal;
			cout<<"\n\n\t\tEmployee Address :"<<address;
			cout<<"\n\n\t\tEmployee Email :"<<email;
			cout<<"\n\n\t\tEmployee Phone :"<<phone;
			cout<<"\n\n\t\tEmployee Department :"<<department;
			cout<<"\n\n Group ID :"<<group_id;
			cout<<"\n\n\t\tEmployee Leaves Taken :"<<leaves;
			cout << "\n\t\t   CL : " << cl << "  SL : " << sl << "  PL : " << pl;
			cout<<"\n\n\t\tEmployee Project :"<<project;
			found++;
			}
			
		}
		file.close();
		if(found == 0)
		cout<<"\n\n Employee Department Can't Found...";
	}

	
// Modify Employee Records with Validation
void emp::modify()
{
	system("cls");
	int sall, test_id, found = 0;
	string name1, address1, email1, phone1, dept1, proj1;
	fstream file, file_out;
	int cl, sl, pl;

	cout << "\n\n\t\t\tModify Record";
	file.open("emp.txt", ios::in);

	if (!file)
	{
		cout << "\n\n File Opening Error...";
		getch();
		menu();
		return;
	}

	cout << "\n\n Employee ID For Modify: ";
	cin >> test_id;

	file_out.open("emp1.txt", ios::out);

	while (file >> emp_id >> name >> sal >> address >> email >> phone >> department >> group_id >> leaves >> cl >> sl >> pl >> project)
	{
		if (emp_id == test_id)
		{
			system("cls");
			cout << "\n\n\t\t\tModify Record";
			//cout << "\n\n (Press 0 or leave to keep current value)";

			cout << "\n\n Employee Name (" << name << "): ";
			cin >> name1;
			if(name1 != "0") name = name1;
			
			cout << " Employee Salary (" << sal << "): ";
			cin >> sall;
			if(sall != 0) sal = sall;
			
			cout << " Employee Address (" << address << "): ";
			cin >> address1;
			if(address1 != "0") address = address1;
			
			// Email validation
			cout << " Employee Email (" << email << ") : ";
			cin >> email1;
			if(email1 != "0")
			{
				while(!validate_email(email1))
				{
					cout << "\n Invalid Email! : ";
					cin >> email1;
					if(email1 == "0") break;
				}
				if(email1 != "0") email = email1;
			}
			
			// Phone validation
			cout << " Employee Phone (" << phone << ") [0 to skip]: ";
			cin >> phone1;
			if(phone1 != "0")
			{
				while(!validate_phone(phone1))
				{
					cout << "\n Invalid Phone! Must be 10 digits [0 to skip]: ";
					cin >> phone1;
					if(phone1 == "0") break;
				}
				if(phone1 != "0") phone = phone1;
			}
			
			cout << " Employee Department (" << department << "): ";
			cin >> dept1;
			if(dept1 != "0") department = dept1;
			
			cout << " Employee Project (" << project << "): ";
			cin >> proj1;
			if(proj1 != "0") project = proj1;

			found = 1;
			cout << "\n\n Record Modified Successfully for ID: " << emp_id << "\n";
		}

		// Write all records back
		file_out << emp_id << " " << name << " " << sal << " " << address << " "
				 << email << " " << phone << " " << department << " " << group_id << " "
				 << leaves << " " << cl << " " << sl << " " << pl << " " << project << "\n";
	}

	file.close();
	file_out.close();

	if (found)
	{
		remove("emp.txt");
		rename("emp1.txt", "emp.txt");
	}
	else
	{
		cout << "\n\n Employee ID Not Found...";
		remove("emp1.txt");
	}

	getch();
}

// Delete Employee Records
void emp::del()
{
	system("cls");
	int test_id, found = 0;
	int cl, sl, pl;
	fstream file, file1, gfile, gout;
	cout << "\n\n\t\t\tDelete Record";
	file.open("emp.txt", ios::in);
	if (!file)
	{
		cout << "\n\n File Opening Error...";
		getch();
		menu();
		return;
	}
	cout << "\n\n Employee ID For Delete :";
	cin >> test_id;
	file1.open("emp1.txt", ios::out);
	while (file >> emp_id >> name >> sal >> address >> email >> phone >> department >> group_id >> leaves >> cl >> sl >> pl >> project)
	{
		if (test_id == emp_id)
		{
			cout << "\n\n Record Deleted Successfully for ID :" << emp_id << "\n";
			found++;
		}
		else
		{
			file1 << emp_id << " " << name << " " << sal << " " << address << " " << email << " " << phone << " " << department << " " << group_id << " " << leaves << " " << cl << " " << sl << " " << pl << " " << project << "\n";
		}
	}
	file.close();
	file1.close();
	remove("emp.txt");
	rename("emp1.txt", "emp.txt");
	
	// Fixed: Open group.txt in READ mode (ios::in) instead of APPEND mode
	gfile.open("group.txt", ios::in);
	if (gfile)
	{
		gout.open("group1.txt", ios::out);
		int gid, eid, salary;
		while (gfile >> gid >> eid >> salary)
		{
			if (test_id != eid)
				gout << gid << " " << eid << " " << salary << "\n";
		}
		gfile.close();
		gout.close();
		remove("group.txt");
		rename("group1.txt", "group.txt");
	}
	else
	{
		gfile.close();
	}
	
	if (found == 0)
		cout << "\n\n Employee ID Can't Found...";
}
	
// Employees group Records
void emp::group()
{
	system("cls");
	fstream file;
	int gid,eid,salary;
	cout << "\n\n\t\t\tGroup Record";
	file.open("group.txt", ios::in);
	if (!file)
	{
		cout << "\n\n File Opening Error...";
		getch();
		menu();
		return;
	}
	while (file >> gid >> eid >> salary)
	{
		cout << "\n\n\n\n Group ID : " << gid;
		cout << "\n\n\t\t Employee ID : " << eid;
		cout << "\n\n Employee Salary : " << salary << "\n";
	}
	file.close();
}
	
// Search group Records
	void emp::search_group()
	{
		system("cls");
		int test_id,found=0,emp_count=0,sal_count=0;
		int gid,eid,salary;
		fstream file;
		cout<<"\n\n\t\t\t\tSearch Group Record";
		file.open("group.txt",ios::in);
		if(!file)
		{
			cout<<"\n\n File Openning Error...";
			getch();
			menu();
			return;
		}
		cout<<"\n\n Group ID For Search :";
		cin>>test_id;
		system("cls");
		cout<<"\n\n\t\t\t\tSearch Group Record";
		while(file >> gid >> eid >> salary)
		{
			if(test_id == gid)
			{
				cout<<"\n\n\n Group ID : "<<gid;
				cout<<"\n\n\t\tEmployee ID :" <<eid;
				cout<<"\n\n Employee Salary : "<<salary;
				found++;
				emp_count++;
				sal_count += salary;
			}
		}
		file.close();
		if(found !=0)
		{
			cout<<"\n\n\n Group ID : "<<test_id;
			cout<<"\n\n\t\tTotal Employee :"<<emp_count;
			cout<<"\n\n Total Salary : "<<sal_count<<"\n";
		}
		else
		{
		cout<<"\n\n Group ID Can't Found...";
		}
	}
	
// Show All Groups Function
void emp::show_group()
{
    system("cls");
    int emp_count = 0, sal_count = 0, emp_total = 0, sal_total = 0;
    fstream file, file1;
    int gid, eid, salary;
    int current_gid, prev_gid = -1;
    bool first_group = true;
    
    cout << "\n\n\t\t\t\tShow All Groups";
    cout << "\n================================================================";
    
    file.open("group.txt", ios::in);
    if (!file)
    {
        cout << "\n\n File Opening Error...";
        getch();
        menu();
        return;
    }
    
    // Read all group IDs and process unique ones
    while (file >> gid >> eid >> salary)
    {
        current_gid = gid;
        
        // If we encounter a new group ID
        if (current_gid != prev_gid)
        {
            // Print previous group summary (if not first)
            if (!first_group)
            {
                cout << "\n\n Group ID : " << prev_gid;
                cout << "\n\t\t Total Employees : " << emp_count;
                cout << "\n   Total Salary : " << sal_count;
                cout << "\n----------------------------------------------------------------";
                
                emp_count = 0;
                sal_count = 0;
            }
            first_group = false;
            prev_gid = current_gid;
        }
        
        // Accumulate for current group
        emp_count++;
        sal_count += salary;
        emp_total++;
        sal_total += salary;
    }
    
    // Print the last group
    if (prev_gid != -1)
    {
        cout << "\n\n Group ID : " << prev_gid;
        cout << "\n\t\t Total Employees : " << emp_count;
        cout << "\n   Total Salary : " << sal_count;
        cout << "\n----------------------------------------------------------------";
    }
    
    file.close();
    
    // Overall summary
    cout << "\n\n================================================================";
    cout << "\n\n Overall Total Employees : " << emp_total;
    cout << "\n\t\tOverall Total Salary : " << sal_total;
    cout << "\n================================================================";
}
// Salary Report with Bonus
	void emp::salary_report()
{
    system("cls");
    int total_emp = 0;
    double total_payout = 0;
    double bonus_percent = 10.0;   // 10% bonus
    int cl, sl, pl;
    fstream file;

    cout << "\n\n\t\t\t Salary Report with Bonus";
    cout << "\n------------------------------------------------------------------";
    cout << "\n Emp_ID\tName\t\tSalary\tBonus\tTotal Salary";
    cout << "\n------------------------------------------------------------------";

    file.open("emp.txt", ios::in);
    if (!file)
    {
        cout << "\n\n File Opening Error...";
        getch();
        menu();
        return;
    }

    while (file >> emp_id >> name >> sal >> address >> email >> phone >> department >> group_id >> leaves >> cl >> sl >> pl >> project)
    {
        double bonus = sal * bonus_percent / 100.0;
        double payout = sal + bonus;

        total_emp++;
        total_payout += payout;

        cout << "\n " << emp_id
             << "\t" << name
             << "\t\t" << sal
             << "\t" << bonus
             << "\t" << payout;
    }

    cout << "\n------------------------------------------------------------------";
    cout << "\n Total Employees: " << total_emp;
    cout << "\n Total Payout (Salary + Bonus): " << total_payout;
    cout << "\n------------------------------------------------------------------";

    file.close();
    getch();
}

// Project Assignment
	void emp::project_assignment()
	{
		system("cls");
		int test_id,found=0;
		string new_proj;
		int cl,sl,pl;
		fstream file,file_out;
		cout<<"\n\n\t\t\tProject Assign :";
		file.open("emp.txt",ios::in);
		file_out.open("emp1.txt",ios::out);
		if(!file || !file_out)
		{
			cout<<"\n\n File Openning Error...";
			getch();
			menu();
		}
		cout<<"\n\n Employee ID To Assign Project :";
		cin>>test_id;
		cout<<"\n\n Enter The New Project Name: ";
		cin>>new_proj;
		while (file >> emp_id >> name >> sal >> address >> email >> phone >> department >> group_id >> leaves >> cl >> sl >> pl >> project)
		{
			if(test_id == emp_id)
			{
				project=new_proj;
				cout<<"\n\n Project Assign Successfully...";
				found++;
			}
				file_out<<emp_id<<" "<<name<<" "<<sal<<" "<<address<<" "<<email<<" "<<phone<<" "<<department<<" "<<group_id<<" "<<leaves<<" "<<cl<<" "<<sl<<" "<<pl<<" "<<project<<"\n";
		}
		file.close();
		file_out.close();
		remove("emp.txt");
		rename("emp1.txt","emp.txt");
		
		if(found == 0)
		cout<<"\n\n Project can't Assign ...";
	}

//Update Leaves	
void emp::update_leaves()
{
    system("cls");
    int test_id, add_leaves, found = 0;
    string leave_type;
    int cl = 0, sl = 0, pl = 0;

    // Max leaves per type
    const int MAX_CL = 12;
    const int MAX_SL = 10;
    const int MAX_PL = 15;	

    fstream file, file_out;
    file.open("emp.txt", ios::in);
    file_out.open("emp1.txt", ios::out);

    if (!file || !file_out)
    {
        cout << "\n\n File Opening Error...";
        getch();
        menu();
        return;
    }

    cout << "\n\n\t\t\tUpdate Leaves (With Type + Max Limit)";
    cout << "\n\n Enter Employee ID: ";
    cin >> test_id;

    cout << "\n Leave Type (CL/SL/PL): ";
    cin >> leave_type;

    cout << "\n Enter number of leaves to add: ";
    cin >> add_leaves;

    while (file >> emp_id >> name >> sal >> address >> email >> phone >> department >> group_id >> leaves >> cl >> sl >> pl >> project)
    {
        if (emp_id == test_id)
        {
            found = 1;
            if (leave_type == "CL")
            {
                if (cl + add_leaves > MAX_CL)
                    cout << "\n\n ERROR: CL limit exceeded! Max = " << MAX_CL;
                else
                {
                    cl += add_leaves;
                    leaves = cl + sl + pl;
                    cout << "\n\n CL Updated Successfully!";
                }
            }
            else if (leave_type == "SL")
            {
                if (sl + add_leaves > MAX_SL)
                    cout << "\n\n ERROR: SL limit exceeded! Max = " << MAX_SL;
                else
                {
                    sl += add_leaves;
                    leaves = cl + sl + pl;
                    cout << "\n\n SL Updated Successfully!";
                }
            }
            else if (leave_type == "PL")
            {
                if (pl + add_leaves > MAX_PL)
                    cout << "\n\n ERROR: PL limit exceeded! Max = " << MAX_PL;
                else
                {
                    pl += add_leaves;
                    leaves = cl + sl + pl;
                    cout << "\n\n PL Updated Successfully!";
                }
            }
            else
            {
                cout << "\n\n Invalid Leave Type!";
            }
        }

        file_out << emp_id << " " << name << " " << sal << " " << address << " " << email << " " 
                 << phone << " " << department << " " << group_id << " " << leaves << " " 
                 << cl << " " << sl << " " << pl << " " << project << "\n";
    }

    file.close();
    file_out.close();
    remove("emp.txt");
    rename("emp1.txt", "emp.txt");

    if (!found)
        cout << "\n\n Employee Not Found!";
    getch();
}
// Leave Status Function
void emp::Leaves_status()
{
    system("cls");
    fstream file;
    int found = 0;
    int cl, sl, pl, total_leaves;
    

    cout << "\n\n\t\t\tEmployee Leave Status";
    cout << "\n---------------------------------------------------------";
    cout << "\nEmp_ID\tName\t\tTotal\tCL\tSL\tPL";
    cout << "\n---------------------------------------------------------";

    file.open("emp.txt", ios::in);
    if (!file)
    {
        cout << "\n\n File Opening Error...";
        getch();
        menu();
        return;
    }

    while (file >> emp_id >> name >> sal >> address >> email >> phone >> department >> group_id >> total_leaves >> cl >> sl >> pl >> project)
    {
        cout << "\n" << emp_id
             << "\t" << name
             << "\t\t" << total_leaves
             << "\t" << cl
             << "\t" << sl
             << "\t" << pl;
        found++;
    }

    file.close();

    if (found == 0)
        cout << "\n\n No Employee Records Found!";
    else
        cout << "\n---------------------------------------------------------";

    getch();
}

// Mark Attendance
void emp::mark_attendance()
{
    system("cls");
    int test_id, found = 0;
    string status;
    int cl,sl,pl;
    fstream file, att;

    cout << "\n\n\t\t\tMark Attendance :";
    file.open("emp.txt", ios::in);
    att.open("attendance.txt", ios::app | ios::out);

    if (!file || !att)
    {
        cout << "\n\n File Opening Error...";
        getch();
        menu();
        return;
    }

    cout << "\n\n Enter the Employee ID to Mark Attendance: ";
    cin >> test_id;
    cout << "\n\n Enter the Status (P/A): ";
    cin >> status;

    while (file >> emp_id >> name >> sal >> address >> email >> phone >> department >> group_id >> leaves >> cl >> sl >> pl >> project)
    {
        if (test_id == emp_id)
        {
            att << emp_id << " " << name << " " << status << "\n";
            cout << "\n\n Attendance for " << name << " marked as " << status << "\n";
            found = 1;
            break; 	
        }
    }

    file.close();
    att.close();

    if (!found)
        cout << "\n\n Employee Not Found. Attendance not marked...";
    
    getch();
}

// View Attendance
void emp::view_attendance()
{
    system("cls");
    int test_id, found = 0;
    string emp_name, file_status;
    fstream att;

    cout << "\n\n\t\t\tAttendance Report  :";
    att.open("attendance.txt", ios::in);

    if (!att)
    {
        cout << "\n\n No Attendance Records Found...";
        getch();
        menu();
        return;
    }

    cout << "\n\n Enter the Employee ID: ";
    cin >> test_id;

    cout << "\n\nEmp_ID\tName\t\tStatus\n";
    cout << "--------------------------------\n";

    while (att >> emp_id >> emp_name >> file_status)
    {
        if (emp_id == test_id)
        {
            cout << emp_id << "\t" << emp_name << "\t\t" << file_status << "\n";
            found = 1;
        }
    }

    att.close();

    if (!found)
        cout << "\n\n No attendance records found for this employee.";

    getch();
}
// Change Password Function
void emp::change_password()
{
    system("cls");
    string old_pass, new_pass, confirm_pass;
    char ch;
    fstream file;
    
    cout << "\n\n\t\t\tChange Password";
    cout << "\n\n\n Enter Current Password: ";
    
    old_pass = "";
    for(int i = 0; i < 8; i++)
    {
        ch = getch();
        old_pass += ch;
        cout << "*";
    }
    
    // Check role and verify password
    if (current_role == "Admin")
    {
        string admin_user = "Admin", admin_pass = "admin@12";
        file.open("admin.txt", ios::in);
        if (file)
        {
            file >> admin_user >> admin_pass;
            file.close();
        }
        
        if (old_pass != admin_pass)
        {
            cout << "\n\n\n Incorrect Current Password!";
            getch();
            return;
        }
        
        cout << "\n\n Enter New Password (8 chars): ";
        new_pass = "";
        for(int i = 0; i < 8; i++)
        {
            ch = getch();
            new_pass += ch;
            cout << "*";
        }
        
        cout << "\n\n Confirm New Password (8 chars): ";
        confirm_pass = "";
        for(int i = 0; i < 8; i++)
        {
            ch = getch();
            confirm_pass += ch;
            cout << "*";
        }
        
        if (new_pass != confirm_pass)
        {
            cout << "\n\n\n Passwords do not match!";
            getch();
            return;
        }
        
        file.open("admin.txt", ios::out);
        file << admin_user << " " << new_pass;
        file.close();
        
        cout << "\n\n\n Admin Password Changed Successfully!";
    }
    else if (current_role == "User")
    {
        string user_user = "User", user_pass = "user@123";
        file.open("user.txt", ios::in);
        if (file)
        {
            file >> user_user >> user_pass;
            file.close();
        }
        
        if (old_pass != user_pass)
        {
            cout << "\n\n\n Incorrect Current Password!";
            getch();
            return;
        }
        
        cout << "\n\n Enter New Password (8 chars): ";
        new_pass = "";
        for(int i = 0; i < 8; i++)
        {
            ch = getch();
            new_pass += ch;
            cout << "*";
        }
        
        cout << "\n\n Confirm New Password (8 chars): ";
        confirm_pass = "";
        for(int i = 0; i < 8; i++)
        {
            ch = getch();
            confirm_pass += ch;
            cout << "*";
        }
        
        if (new_pass != confirm_pass)
        {
            cout << "\n\n\n Passwords do not match!";
            getch();
            return;
        }
        
        file.open("user.txt", ios::out);
        file << user_user << " " << new_pass;
        file.close();
        
        cout << "\n\n\n User Password Changed Successfully!";
    }
    
    getch();
}

//main function
int main()
{
	emp e;
	login();
	e.menu();
	getch();
	return 0;
}



