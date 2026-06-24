#include <iostream>
#include<fstream>
#include<string>
#include<chrono>
#include<thread>
#include<limits>

using namespace std;

//=======================================================================
//                          CONSTANTS
//======================================================================

const int  MAX_CLASSMARK = 30;
const int  MAX_EXAMMARK = 70;
const int  MAX_ATTEMPTS = 3;
const string GRADE_FILE = "GradeFile.txt";

//==============================================================
//                 UTILITY FUNCTIONS
//==============================================================

/**
*Display an animated loading bar with a message.
*@param message - Text to display Loading
*@param steps - Number of loading iteractions
*@param delayMs - Delay in milliseconds between steps
*/
void showLoader(const string& message= "Loading...", int steps=5, int delayMs=2000)

{
	for(int i=1; i<= steps; i++)
	{
		cout<<message <<"(" <<i <<"/" <<steps<<")"<<endl;
		this_thread::sleep_for(chrono::milliseconds(delayMs));
	}
}
/**
*Clears the console screen cross-platform.
*/
void clearscreen()
{
#ifdef _WIN32
	system("CLS");
#else
     system("clear");
#endif		
}

/**
* Pauses execution for a given number of seconds
* @param seconds - Duration to wait
*/
void pause(int seconds)
{
	this_thread::sleep_for(chrono::seconds(seconds));
}
/**
* Converts a string to Uppercase for case- intensitive comparison
*@param str - Input string
*@return - Uppercase version of the input string
*/
string  toUpper(string str)
{
	for(char& c :str)
	c= toupper(c);
	return str;
}

/**
* Validates and reads a numeric score within a given range.
*Retries up to MAX_ATTEMPTS times before terminating.
*@param prompt - Label describing the score(e.g., "class score")
*@param maxValue - Maximum allowed value
*@param salutation - student's honorific (e.g., "Mr", "Miss")
*@param lastname - student,s last name
*@return         - valid score entered by the user
*/
double readScore(const string& prompt, double maxValue,
                  const string& salutation, const string& lastname)
{
	double score;
	int attempts=0;
	
	cout<<"Enter"<<salutation <<" " <<lastname <<" "<<prompt<<"(0 -"<<maxValue<<")\n=";
	cin>>score;
	cout<<endl;
	
	while(score < 0 || score > maxValue)
	{
		attempts++;
		int remaining = MAX_ATTEMPTS - attempts;
		
		cout<<"==================ERROR !!!==================="<<endl;
		cout<<"Invalid score Entered. Allowed range:0 -"<<maxValue<<endl;
		
		if(remaining <=0)
		{
		  cout<<"3 consecutive invalid inputs detected."<<endl;
		  cout<<"Programe will terminate in 5 seconds..."<<endl;
		  pause(5);
		  exit(1);		
		}
		
		cout<<"You have" <<remaining <<"attempt(s) left."<<endl;
		cout<<"Re-enter"<<salutation <<" "<<lastname <<" "<<prompt<<"( 0 -"<<maxValue<<")\n";
		cin>>score;
		cout<<endl;
	}
		
		return score;
	}
		
		
		
		//===========================================
		//           GRADE LOGIC FUNCTION
		//===========================================
		
		/*
		*Assigns an honorific title based on gender input.
		*@param gender - Gender string entered by user
		*@return  - "Mr" , "Miss" , or "Unknown"
		*/
		string assignSalutation(const string& gender)
		{
			string g = toUpper(gender);
			if   (g=="MALE")      return "Mr";
			else if (g=="FEMALE") return "Miss";
			else                  return "Unknown";
			}	
			
	/**
	* Calculates and returns a letter grade based on total score.
	*@param total - combined class+ exam score
	*@return - Letter gradind string
	*/
	string calculateGrade(double total)
	{
		if     (total >=95) return "A+";
		else if(total >=90) return "A";
		else if(total >=85) return"B";
		else if(total >=80) return"C";
		else if(total >=75) return"D";
		else if(total >=70) return"E";
		else if(total >=65) return"F";
		else if(total >=0) return"F+ (Disappointed)";
		else               return "Invalid";	
	}
     
     //===============================================
     //                FILE I/O FUNCTIONS
     //================================================
     
     void  saveRecord(const string& operatorName,
	                  const string&salutation, const string& firstName,
					  const string& lastname,   const string& othername,
					  const string& gender ,  const string& subject,
					  double classmark,  double exammark,
					  double average,  double total,
					  const string& grade)
{
	ofstream outputFile(GRADE_FILE, ios::app);
	
	if (!outputFile)
	{
		cerr<<"Error: Could not open" <<GRADE_FILE <<"for writing."<<endl;
		return;
	}
	
	outputFile<<"====================================================================="<<endl;
	outputFile<<"                      Student Exam Record                            "<<endl;
	outputFile<<"====================================================================="<<endl;
	outputFile<<"Operator Name        :"<<operatorName                                <<endl;
	outputFile<<"Student Full Name    :"<<salutation <<" "
	                                    <<firstName  <<" "
	                                    <<lastname   <<" "
	                                    <<othername  <<" "                         <<endl;
	outputFile<<"Gender               :"<<gender                                   <<endl;
	outputFile<<"Subject              :"<<subject                                  <<endl;
	outputFile<<"Class score          :"<<classmark                                <<endl;
	outputFile<<"Exam Score           :"<<exammark                                 <<endl;
	outputFile<<"Average Score        :"<<average                                  <<endl;
	outputFile<<"Total Score          :"<<total                                    <<endl;
	outputFile<<"Grade                :"<<grade                                    <<endl;
	outputFile<<"================================================================="<<endl;
	outputFile<<"                             Record End                          "<<endl;
	outputFile<<"================================================================="<<endl;
	outputFile<<endl;
	
	outputFile.close();
	 }					  

/**
*Displays all student rcords from the Grade file.
*/
void displayGradeFile()
{
	ifstream inputFile(GRADE_FILE);
	
	if(!inputFile)
	{
		cerr<<"Error: could not open "<<GRADE_FILE<<"No records found."<<endl;
		return;
	}
	cout<<"===================== Stored Student Records===================="<<endl;
	
	string line;
	while( getline(inputFile,line))
	       cout<<line<<endl;
	       
	  inputFile.close();     	 
}

//=============================================================================
//                    DISPLAY FUNCTIONS
//=============================================================================
void printRecord(const string& operatorName,
	                  const string&salutation, const string& firstName,
					  const string& lastname,   const string& othername,
					  const string& gender ,  const string& subject,
					  double classmark,  double exammark,
					  double average,  double total,
					  const string& grade)
{
	cout<<"================================================================="<<endl;
	cout<<"                           Student Exam Record                   "<<endl;
	cout<<"================================================================="<<endl;
	cout<<"Operator Name        :"<<operatorName                             <<endl;
	cout<<"Student Full Name    :"<<salutation <<" "
	                              <<firstName  <<" "
	                              <<lastname   <<" "
	                              <<othername  <<" "                         <<endl;
	cout<<"Gender               :"<<gender                                   <<endl;
	cout<<"Subject              :"<<subject                                  <<endl;
	cout<<"Class score          :"<<classmark                                <<endl;
	cout<<"Exam Score           :"<<exammark                                 <<endl;
	cout<<"Average Score        :"<<average                                  <<endl;
	cout<<"Total Score          :"<<total                                    <<endl;
	cout<<"Grade                :"<<grade                                    <<endl;
	cout<<"================================================================="<<endl;
	cout<<"                             Record End                          "<<endl;
	cout<<"================================================================="<<endl;
	cout<<endl;
}

//=======================================================================
//                 CORE WORKFLOW FUNCTIONS
//=======================================================================

/**
*Handles the full process of recording a single student's data
*Loops until the user decides to stop entering records
*@param operatorName - Instructor's name (passed in from main)
*/
void runRecordMode(const string& operatorName)
{
	bool continueEntry=true;
	
	while (continueEntry)
	{
		clearscreen();
		
		cout<<"====================================================================="<<endl;
		cout<<"Welcome,"<<operatorName<<endl;
		cout<<"                         Student Data Entry System                   "<<endl;
		cout<<"====================================================================="<<endl;
		cout<<endl;
		
		//--Student name
		string firstname,lastname , othername;
		cout<<"Enter Student Name      ::Firstname   Lastname    Othername\n =";
		cin>>firstname>>lastname>>othername;
		cout<<endl;
		
		//--Gender
		string gender;
		cout<<"Enter Student Gender ::Male / Femmale\n =";
		cin>>gender;
		cout<<endl;
		
		string salutation = assignSalutation(gender);
		
		//--subject
		string subject;
		cout<<"Enter"<<salutation<<" "<<lastname <<"'s Subject\n=";
		cin>>subject;
		cout<<endl;
		
		//---scores (validated)
		double classmark = readScore("Class Score",MAX_CLASSMARK,salutation,lastname);
		double exammark  = readScore("Exam Score",MAX_EXAMMARK,salutation,lastname);
		
		//--calculations
		double total   = classmark + exammark;
		double average = total / 2.0;
		string grade   = calculateGrade(total);
		
		//--output to console
	printRecord(operatorName,salutation,firstname,lastname,othername,
	            gender, subject, classmark,exammark, average,total,grade);
				
		//--save to file	
	printRecord(operatorName,salutation,firstname,lastname,othername,
	            gender, subject, classmark,exammark, average,total,grade);
	
	cout<<"Record saved successfully to"<<GRADE_FILE<<" ."<<endl <<endl;;
	
	//--post-entry menu
	string choice;
	cout<<"Type Yes     : Enter another student record"<<endl;
	cout<<"Type Data    : View all saved records"      <<endl;
	cout<<"Type No      : End the program"             <<endl;
	cout<<" == ";
	cin>> choice;
	cout<< endl;
	
	string choiceUp = toUpper(choice);
	
	if (choiceUp == "YES") 
	{
		//loop continues - next itration enters new student
		continue;
	}
	else if (choiceUp == "DATA")	
	{
		clearscreen();
		cout<<"Processing request,please wait..."<<endl;
		pause(2);
		
		thread loaderThread(showLoader, "Loading...", 3 ,1000);
		loaderThread.join();
		clearscreen();
		
		displayGradeFile();
		
		cout<<endl;
		cout<<"Press Enter to continue..."<<endl;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cin.get();
	}
	else if (choiceUp == "No")
	{
		continueEntry = false;
	}
	else
	{
		cout<<"Invalid Input. Returning to main menu..."<<endl;
		pause(2);
		continueEntry = false;
	}
  }
}				  

/**
*Handles the view records flow: shows all saved records,
*then offers to switch to records mode or exit.
*@param operatorName - Instructor's name
*/

void runViewMode(const string& operatorName)
{
	clearscreen();
	cout<<"Processing request, please wait..."<<endl;
	pause(2);
	
	thread loaderThread(showLoader, "Loading...", 3 ,1000);
	loaderThread.join();
	clearscreen();
	
	displayGradeFile();
	
	cout<<endl;
	string record;
	cout<<"Type Record : Enter new student record"<<endl;
	cout<<"Type End    : Terminate the program"   <<endl;
	cout<<"==";
	cin>> record;
	cout<<endl;
	
	string recordUp = toUpper(record);
	
	if (recordUp == "RECORD")
	{
		runRecordMode(operatorName);
	}
	else if (recordUp =="END")
	{
		cout<<"==================================================="<<endl;
		cout<<"                 Terminating Program               "<<endl;
		cout<<"==================================================="<<endl;
		pause(3);
	}
	else
	{
		cout<<"Invalid Input. Program will terminate."<<endl;
		pause(3);
	}	
} 

     //======================================================================
     //                        MAIN
     //======================================================================
int main()
{
	//--welcome banner & operator Login
	cout<<"=================================================================="<<endl;
	cout<<"                      Skyline nternatinal School                  "<<endl;
	cout<<"                  Instructor's Data Management System               "<<endl;
	cout<<"=================================================================="<<endl;
	cout<<"| Enter Instructors Name\n =";
	
	string operatorName;
	cin>>operatorName;
	cout<<endl;
	
	//--Boot Loader
	thread loaderThread(showLoader, "Loading...",5,2000);
	loaderThread.join();
	clearscreen();
	
	//--Main menu
	string flow;
	cout<<"Type Record : Calculate & save Student data"<<endl;
	cout<<"Type View   : View all saved students data "<<endl;
	cout<<"==";
	cin>>flow;
	cout<<endl;
	
	string flowUp = toUpper (flow);
	
	if (flowUp == "RECORD")
	{
		runRecordMode(operatorName);
	}
	else if(flowUp == "VIEW")
	 {
	 	runViewMode(operatorName);
	}
	else
	{
		cout<<"Invalid input. program will terminate."<<endl;
		pause(3);
		return 1;
	}
	
	cout<<"========================================================"<<endl;
	cout<<"        Thank you,"<<operatorName <<"!    "<<endl;
	cout<<"========================================================"<<endl;
	
	return 0;	
}	