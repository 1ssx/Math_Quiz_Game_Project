#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

enum enQuestionsLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };
enum enOperationType { Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5 };

struct stQuestion
{
	int Number1 = 0;
	int Number2 = 0;
	enOperationType OperationType;
	enQuestionsLevel QuestionLevel;
	int CorrectAnswer = 0;
	int PlayerAnswer = 0;
	bool AnswerResult = false;
};
struct stQuizz
{
	stQuestion QuestionList[100]; // array of question  ^^
	short NumberOfQuestions;
	enQuestionsLevel QuestionsLevel;
	enOperationType OpType;
	short NumberOfWrongAnswers = 0;
	short NumberOfRightAnswers = 0;
	bool isPass = false;
};

int RandomNumber(int From, int To)
{
	return rand() % (To - From + 1) + From;
}
short ReadNumber(string Message, short From, short To)
{
	short Number;
	do
	{
		cout << Message;
		cin >> Number;

	} while (Number < From || Number > To);
	return Number;
}
short ReadHowManyQuestions()
{
	short NumberOFQuestions = 0;
	return NumberOFQuestions = ReadNumber("How many questions do you want to answer? ", 1, 10);

}
enQuestionsLevel ReadQuestionsLevel()
{
	short Level = 0;
	Level = ReadNumber("Enter question level:  [1]Easy, [2]Med, [3]Hard, [4]Mix : ", 1, 4);
	return enQuestionsLevel(Level);

}
enOperationType ReadQuestionsOperationType()
{
	short OperationType = 0;
	OperationType = ReadNumber("Enter question Operation:  [1]Add, [2]Sup, [3]Mult, [4]Div, [5]Mix : ", 1, 5);
	return enOperationType(OperationType);

}
string GetOpTypeSybol(enOperationType OpType)
{
	switch (OpType)
	{
	case Add:
		return "+";
	case Sub:
		return "-";
	case Mult:
		return "x";
	case Div:
		return "/";
	default:
		return "Mix";
	}
}
int SimpleCalculator(int Number1, int Number2, enOperationType OpType)
{
	switch (OpType)
	{
	case Add:
		return Number1 + Number2;
	case Sub:
		return Number1 - Number2;
	case Mult:
		return Number1 * Number2;
	case Div:
		return Number1 / Number2;
	default:
		return Number1 + Number2;

	}
}
//enOperationType GetRandomOpTypeForMix()
//{
//	return (enOperationType) RandomNumber(1, 4);
//}
stQuestion GenerateQuestions(enQuestionsLevel Level, enOperationType OpType)
{
	if (Level == enQuestionsLevel::Mix)
	{
		Level = (enQuestionsLevel)RandomNumber(1, 3);
	}
	if (OpType == enOperationType::MixOp)
	{
		OpType = (enOperationType)RandomNumber(1, 4);
	}

	stQuestion Question;
	Question.OperationType = OpType;
	
	switch (Level)
	{
	case enQuestionsLevel::EasyLevel:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);
		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = Level;
		return Question;
	case enQuestionsLevel::MedLevel:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);
		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = Level;
		return Question;
	case enQuestionsLevel::HardLevel:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);
		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = Level;
		return Question;
	}
	return Question;
}
void GenerateQuizQuestions(stQuizz &Quiz)
{
	for (int i = 0; i < Quiz.NumberOfQuestions; i++)
	{
		Quiz.QuestionList[i] = GenerateQuestions(Quiz.QuestionsLevel, Quiz.OpType);
	}
}
void PrintTheQuestions(stQuizz &Quiz, short NumQue)
{
	cout << "\n";
	cout << "Question [" << NumQue + 1 << "/" << Quiz.NumberOfQuestions << "] \n\n";
	cout << Quiz.QuestionList[NumQue].Number1 << "\n";
	cout << Quiz.QuestionList[NumQue].Number2 << " ";
	cout << GetOpTypeSybol(Quiz.QuestionList[NumQue].OperationType);
	cout << "\n__________" << endl;
}
int ReadQuestionAnswer()
{
	int n = 0;
	cin >> n;
	return n;
}
void Resetscreen()
{
	system("cls");
	system("color 0F");
}
void CorrectTheQuestionAnswer(stQuizz& Quizz, short NumQue)
{
	if (Quizz.QuestionList[NumQue].PlayerAnswer != Quizz.QuestionList[NumQue].CorrectAnswer)
	{
		Quizz.QuestionList[NumQue].AnswerResult = false;
		Quizz.NumberOfWrongAnswers++;

		cout << "Wrong Answers ! \n";
		cout << "The Correct Answer is : " << Quizz.QuestionList[NumQue].CorrectAnswer;
		cout << endl;
	}
	else
	{
		Quizz.QuestionList[NumQue].AnswerResult = true;
		Quizz.NumberOfRightAnswers++;
		cout << "Right Answers \n";
		cout << "\n";
	}
	// باقي الوان الشاشة

}
void AskAndCorrectQuestionListAnswers(stQuizz& Quizz)
{
	for (short i = 0; i < Quizz.NumberOfQuestions; i++)
	{
		PrintTheQuestions(Quizz , i);
		Quizz.QuestionList[i].PlayerAnswer = ReadQuestionAnswer();
		CorrectTheQuestionAnswer(Quizz, i);
	}
	if (Quizz.NumberOfRightAnswers >= Quizz.NumberOfRightAnswers)
	{
		Quizz.isPass = true;
	}
	else
	{
		Quizz.isPass = false;
	}
	//Quizz.isPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfRightAnswers);
}
string GetFinalResultsText(bool Pass)
{
	if (Pass)
		return "PASS :-)";
	else
		return "Fail :-(";
}
string GetQuestionLevelText(enQuestionsLevel QuestionLevel)
{
	string arrQuestionLevelText[4] = { "Easy","Med","Hard","Mix" };
	return arrQuestionLevelText[QuestionLevel - 1];
}
void PrintQuizzResults(stQuizz Quizz)
{
	cout << "\n";
	cout << "__________________________________________\n";
	cout << " Final Resutls is " << GetFinalResultsText(Quizz.isPass);
	cout << "\n__________________________________________\n";

	cout << "Number of Questions: " << Quizz.NumberOfQuestions << endl;
	cout << "Questions Level    : " << GetQuestionLevelText(Quizz.QuestionsLevel) << endl;
	cout << "OpType             : " << GetOpTypeSybol(Quizz.OpType) << endl;
	cout << "Number of Right Answers: " << Quizz.NumberOfRightAnswers << endl;
	cout << "Number of Wrong Answers: " << Quizz.NumberOfWrongAnswers << endl;
	cout << "__________________________________________\n";
}
void Play()
{
	stQuizz Q;
	Q.NumberOfQuestions = ReadHowManyQuestions();
	Q.QuestionsLevel = ReadQuestionsLevel();
	Q.OpType = ReadQuestionsOperationType();

	GenerateQuizQuestions(Q);
	AskAndCorrectQuestionListAnswers(Q);
	PrintQuizzResults(Q);
}
void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		//ResetScreen();
		Play();

		cout << endl << "Do you want to play again? Y/N? ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}








int main()
{
	srand(time(NULL));
	StartGame();


}

