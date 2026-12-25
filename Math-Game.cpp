#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;



// ----- Enumeration -----

enum enQuestionLevel { Easy = 1, Medium = 2, Hard = 3, Mix = 4 };
enum enOperationType { Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5 };


// ----- Structions -----

struct stQuestion
{
	short Number1 = 0;
	short Number2 = 0;
	enOperationType OpType = MixOp;
	enQuestionLevel QuestionLevel = Easy;
	short CorrectAnswer = 0;
	short PlayerAnswer = 0;
	bool AnswerResult = false;
};

struct stQuizz
{
	stQuestion QuestionList[100];
	short NumberOfQuestions = 0;
	enQuestionLevel QuestionLevel = Mix;
	enOperationType OpType = MixOp;
	short NumberOfRightAnswers = 0;
	short NumberOfWrongAnswers = 0;
	bool IsPass = false;
};



// ----- Helper Functions -----

short GetRandomNumber(short From, short To)
{
	return rand() % (To - From + 1) + From;
}

string GetQuestionLevelText(enQuestionLevel QuestionLevel)
{
	string arrLevel[4] = { "Easy", "Medium", "Hard", "Mix" };
	return arrLevel[QuestionLevel - 1];
}

string Spaces(short NumberOfSpaces)
{
	string Space = "";

	for (short i = 1; i <= NumberOfSpaces; i++)
	{
		Space += " ";
	}

	return Space;
}

string GetOpTypeSymbol(enOperationType OpType)
{
	switch (OpType)
	{
	case enOperationType::Add:
		return "+";

	case enOperationType::Sub:
		return "-";

	case enOperationType::Mult:
		return "*";

	case enOperationType::Div:
		return "/";

	default:
		return "Mix";
	}
}

string GetFinalResultText(bool IsPass)
{
	return (IsPass) ? "PASS :-)" : "FAIL :-(";
}

void SetScreenColor(bool IsPass)
{
	switch (IsPass)
	{
	case true:
		system("color 2F");
		break;

	default:
		system("color 4F");
	}
}



// ----- Game Logic -----

short ReadHowManyQustions()
{
	short NumberOfQuestion;

	do
	{
		cout << "How many questions do you want to answer? [1-10]: ";
		cin >> NumberOfQuestion;
		cout << endl;

	} while (NumberOfQuestion < 1 || NumberOfQuestion > 10);


	return NumberOfQuestion;
}

enQuestionLevel ReadQuestionLevel()
{
	short QuestionLevel = 0;

	do
	{
		cout << "Enter question level:\n[1]:Easy, [2]:Med, [3]:Hard, [4]:Mix ==> ";
		cin >> QuestionLevel;
		cout << endl;

	} while (QuestionLevel < 1 || QuestionLevel > 4);

	return (enQuestionLevel) QuestionLevel;
}

enOperationType ReadOpType()
{
	short OpType = 0;

	do
	{
		cout << "Enter operation type:\n[1]:Add, [2]:Sub, [3]:Mult, [4]:Div, [5]:Mix ==> ";
		cin >> OpType;
		cout << endl;

	} while (OpType < 1 || OpType > 5);

	return (enOperationType) OpType;
}

enOperationType GetRandomOpType()
{
	return (enOperationType) GetRandomNumber(1, 4);
}

short SimpleCalculator(short Number1, short Number2, enOperationType OpType)
{
	switch (OpType)
	{
	case enOperationType::Add:
		return Number1 + Number2;
		break;

	case enOperationType::Sub:
		return Number1 - Number2;
		break;

	case enOperationType::Mult:
		return Number1 * Number2;
		break;

	case enOperationType::Div:
		return Number1 / Number2;
		break;

	default:
		return Number1 + Number2;
	}
}

stQuestion GenerateQuestion(enQuestionLevel QuestionLevel, enOperationType OpType)
{
	stQuestion Question;


	if (QuestionLevel == enQuestionLevel::Mix)
		QuestionLevel = (enQuestionLevel) GetRandomNumber(1, 3);

	if (OpType == enOperationType::MixOp)
		OpType = GetRandomOpType();

	Question.OpType = OpType;

	switch (QuestionLevel)
	{
	case enQuestionLevel::Easy:
		Question.Number1 = GetRandomNumber(1, 10);
		Question.Number2 = GetRandomNumber(1, 10);

		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OpType);
		Question.QuestionLevel = QuestionLevel;
		break;

	case enQuestionLevel::Medium:
		Question.Number1 = GetRandomNumber(10, 50);
		Question.Number2 = GetRandomNumber(10, 50);

		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OpType);
		Question.QuestionLevel = QuestionLevel;
		break;

	case enQuestionLevel::Hard:
		Question.Number1 = GetRandomNumber(50, 100);
		Question.Number2 = GetRandomNumber(50, 100);

		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OpType);
		Question.QuestionLevel = QuestionLevel;
		break;
	}

	return Question;
}

void GenerateQuizzQuestions(stQuizz& Quizz)
{
	for (short Question = 0; Question < Quizz.NumberOfQuestions; Question++)
	{
		Quizz.QuestionList[Question] = GenerateQuestion(Quizz.QuestionLevel, Quizz.OpType);
	}
}

short ReadQuestionAnswer()
{
	short Answer = 0;

	cout << Spaces(4);
	cin >> Answer;

	return Answer;
}

void CorrectTheQuestionAnswers(stQuizz& Quizz, short QuestionNumber)
{
	if (Quizz.QuestionList[QuestionNumber].PlayerAnswer != Quizz.QuestionList[QuestionNumber].CorrectAnswer)
	{
		Quizz.QuestionList[QuestionNumber].AnswerResult = false;
		Quizz.NumberOfWrongAnswers++;

		cout << endl << "Wrong Answer :-(";
		cout << endl << "The Right Answer is: "
			<< Quizz.QuestionList[QuestionNumber].CorrectAnswer;
		cout << "\n\n";
	}
	else
	{
		Quizz.QuestionList[QuestionNumber].AnswerResult = true;
		Quizz.NumberOfRightAnswers++;

		cout << endl << "Right Answer :-)";
		cout << "\n\n";
	}

	SetScreenColor(Quizz.QuestionList[QuestionNumber].AnswerResult);
}



// ----- Printing -----

void PrintTheQuestion(stQuizz& Quizz, short QuestionNumber)
{
	cout << endl << "Question [" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "]";
	cout << endl << Spaces(4) << Quizz.QuestionList[QuestionNumber].Number1;
	cout << endl << Spaces(4) << Quizz.QuestionList[QuestionNumber].Number2 << " ";
	cout << GetOpTypeSymbol(Quizz.QuestionList[QuestionNumber].OpType);
	cout << endl << "--------------" << endl;
}

void ShowQuizzResult(stQuizz Quizz)
{
	cout << endl << "-----------------------------";
	cout << endl << "  Final Result is " << GetFinalResultText(Quizz.IsPass);
	cout << endl << "-----------------------------";

	SetScreenColor(Quizz.IsPass);

	cout << endl << "Number of Questions: " << Quizz.NumberOfQuestions;
	cout << endl << "Question Level     : " << GetQuestionLevelText(Quizz.QuestionLevel);
	cout << endl << "Operating Type     : " << GetOpTypeSymbol(Quizz.OpType);
	cout << endl << "Number of Right Answers: " << Quizz.NumberOfRightAnswers;
	cout << endl << "Number of Wrong Answers: " << Quizz.NumberOfWrongAnswers;
	cout << endl << "-----------------------------";
}



// ----- Game Flow -----

void AskAndCorrectQuestionListAnswer(stQuizz& Quizz)
{
	for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
	{
		PrintTheQuestion(Quizz, QuestionNumber);

		Quizz.QuestionList[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();

		CorrectTheQuestionAnswers(Quizz, QuestionNumber);
	}

	Quizz.IsPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers);
}

void PlayMathGame()
{
	stQuizz Quizz;

	Quizz.NumberOfQuestions = ReadHowManyQustions();
	Quizz.QuestionLevel = ReadQuestionLevel();
	Quizz.OpType = ReadOpType();

	GenerateQuizzQuestions(Quizz);
	AskAndCorrectQuestionListAnswer(Quizz);
	ShowQuizzResult(Quizz);
}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	char PlayAgain = 'Y';

	do
	{
		ResetScreen();
		PlayMathGame();

		cout << "\nDo You Want To Play Again? [Y/N]: ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}



int main()
{
	srand((unsigned) time(NULL));

	StartGame();
	return 0;
}
