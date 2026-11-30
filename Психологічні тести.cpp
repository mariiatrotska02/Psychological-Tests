#include <iostream>
#include <string>
#include <fstream>
#include <windows.h>
#include <ctime>
#include <conio.h>
#include <algorithm>
using namespace std;
const int BG_COLOR = 0xB0;
const int BLOCK_COLOR = 0xF0;

void gotoxy(int x, int y) {
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void drawBlock(int x, int y, int width, int height, string text) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, BLOCK_COLOR);
	for (int i = 0; i < height; i++) {
		gotoxy(x, y + i);
		for (int j = 0; j < width; j++) cout << " ";
	}

	gotoxy(x + (width - text.length()) / 2, y + height / 2);
	cout << text;
	SetConsoleTextAttribute(hConsole, BG_COLOR);
}

void clearScreen(){
	system("cls");
}
	
struct UserResult {
	char testName[50];
	int score;
};

struct EgoScore{
		char letter;
		string stateName;
		int score;
	};

void SaveToBinary(const char* name,int score) {
	UserResult res;
	strcpy_s(res.testName, sizeof(res.testName), name);
	res.score = score;
	ofstream file("results.bin", ios::binary | ios::app);
	if (file.is_open()) {
		file.write((char*)&res, sizeof(UserResult));
		file.close();
	}
}

void LockConsoleWindow() {
	system("mode con cols=80 lines=30");
	HWND consoleWindow = GetConsoleWindow();
	LONG style = GetWindowLong(consoleWindow, GWL_STYLE);
	style = style & ~(WS_MAXIMIZEBOX | WS_SIZEBOX);
	SetWindowLong(consoleWindow, GWL_STYLE, style);
}

void LoadFromBinary() {
    ifstream file("results.bin", ios::binary);
    if (!file.is_open()) {
        clearScreen();
        drawBlock(12, 2, 56, 3, "Історія тестувань:");
        cout << "\n\n\n\n  Файл результатів ще не створений або порожній.\n\n  ";
        system("pause");
        return;
    }

    UserResult res;
    int count = 1;
    int recordsPerPage = 15;
    bool hasNext = (bool)file.read((char*)&res, sizeof(UserResult));

    if (!hasNext) {
        clearScreen();
        drawBlock(12, 2, 56, 3, "Історія тестувань:");
        cout << "\n\n\n\n  Файл результатів порожній.\n\n  ";
        system("pause");
        file.close();
        return;
    }
    while (hasNext) {
        clearScreen();
        drawBlock(12, 2, 56, 3, "Історія тестувань:");
        cout << "\n\n\n\n";
        int printedThisPage = 0;
        while (printedThisPage < recordsPerPage && hasNext) {
            cout << "  " << count << ". Тест: " << res.testName << " | Балів: " << res.score << endl;
            count++;
            printedThisPage++;
            hasNext = (bool)file.read((char*)&res, sizeof(UserResult));
        }
        if (hasNext) {
            cout << "\n  [ Натиснiть будь-яку клавiшу для наступної сторiнки (ESC - вихiд) ]";
            char ch = _getch();
            if (ch == 27) break; 
        }
        else {
            cout << "\n  [ Кiнець iсторiї. Натиснiть будь-яку клавiшу для виходу ]";
            _getch();
        }
    }

    file.close();
}

class Test {
protected:
    string name;
    int totalScore;
public:
    Test(string testName) {
        name = testName;
        totalScore = 0;
    }
    virtual void start() = 0;
    string getName() const { return name; }
    int getScore() const { return totalScore; }
    virtual ~Test() {}
};

    class EysenckTest : public Test {
    private:
        string qData[40];
        int scaleScore[4];
    public:
        EysenckTest(string name) : Test(name) {
            for (int i = 0; i < 4; i++) scaleScore[i] = 0;
            string questions[40] = {
                "Не почуваюся впевненим",
                "Нерiдко червонiю через дрiбницi",
                "Мiй сон неспокiйний",
                "Легко впадаю в тугу",
                "Турбуюся через неприємностi, якi iснують поки що лише в моїй уявi",
                "Мене лякають конфлiкти",
                "Люблю «порпатися» у власних недолiках",
                "Мене легко переконати",
                "Я самовразливий",
                "Важко витримую час очiкувань",
                "Нерiдко менi здається безвихiдною ситуацiя,з якої насправдi можна знайти вихiд",
                "Неприємностi дуже мене засмучують",
                "У разi великих неприємностей я схильний до самозвинувачувань",
                "Нещастя й невдачi нiчого мене не навчили",
                "Я часто вiдмовляюся вiд боротьби, вважаючи її марною",
                "Я часто почуваюся беззахисним", 
                "Iнодi я вiдчуваю вiдчай",
                "Зазнаю почуття розгубленостi перед труднощами",
                "Iнодi, у важкi хвилини, поводжуся як дитина, хочу, щоб мене пожалiли",
                "Вважаю недолiки власного характеру невиправними",
                "Залишаю за собою останнє слово",
                "Нерiдко пiд час розмови перебиваю спiврозмовника",
                "Мене легко розсердити",
                "Полюбляю робити зауваження",
                "Прагну бути авторитетом для оточуючих",
                "Не задовольняюся малим, хочу набагато бiльше",
                "Коли розгнiваюся, не вмiю стримуватися",
                "Люблю керувати, а не пiдпорядковуватися",
                "Маю рiзку, грубувату жестикуляцiю",
                "Я мстивий",
                "Менi важко змiнювати звички",
                "Важко переключаю увагу",
                "Дуже насторожено ставлюся до всього нового",
                "Мене важко переконати",
                "Нерiдко мене не залишають думки, яких варто було б позбутися",
                "Важко сходжуся з людьми",
                "Мене засмучує щонайменша змiна плану дiй",
                "Я неохоче йду на ризик",
                "Гостро переживаю вiдхилення вiд установленого мною звичного режиму",
                "Почуваюся на межi можливостей"
            };
            for (int i = 0; i < 40; i++)
                qData[i] = questions[i];
        }
        void start() override {
            for (int i = 0; i < 40; i++) {
                clearScreen();
                drawBlock(12, 1, 56, 3, "Т Е С Т   Г .   А Й З Е Н К А");
                cout << "\n\n\n  Питання " << (i + 1) << "/40:\n\n  " << qData[i] << "\n\n";
                cout << "  [1] Так  | [2] Не знаю  | [3] Нi \n\n  Ваш вибiр (цифра): ";

                bool validInput = false;
                while (!validInput) {
                    char ch = _getch();
                    if (ch == '1') { scaleScore[i / 10] += 2; validInput = true; }
                    else if (ch == '2') { scaleScore[i / 10] += 1; validInput = true; }
                    else if (ch == '3') { scaleScore[i / 10] += 0; validInput = true; }
                }
            }
            totalScore = scaleScore[0] + scaleScore[1] + scaleScore[2] + scaleScore[3];
            printResult();
        }
    private:
        void printResult() {
            clearScreen();
            drawBlock(12, 1, 56, 3, "Р Е З У Л Ь Т А Т И   Т Е С Т У   А Й З Е Н К А");
            cout << "\n\n\n";
            string scaleNames[4] = { "Тривожність", "Фрустрація", "Агресивність", "Ригідність" };
            for (int i = 0; i < 4; i++) {
                cout << scaleNames[i] << ": " << scaleScore[i] << " балiв\n  ";
                int s = scaleScore[i];
                if (i == 0) {
                    if (s <= 7) cout << " Ви не тривожнi.";
                    else if (s <= 14) cout << " Середня тривожнiсть, рiвень допустимий.";
                    else cout << " Ви надто тривожнi.";
                }
                else if (i == 1) {
                    if (s <= 7) cout << " Ви маєте високу самооцiнку, стiйкi до невдач i не боїтеся труднощiв.";
                    else if (s <= 14) cout << " Середнiй рiвень фрустрацiї.";
                    else cout << " У Вас низька самооцiнка, уникаєте труднощiв, боїтеся невдач, остерiгаєтеся конфлiктiв.";
                }
                else if (i == 2) {
                    if (s <= 7) cout << " Ви спокiйнi й врiвноваженi.";
                    else if (s <= 14) cout << " Середнiй рiвень агресивностi.";
                    else cout << " Ви агресивнi, нестриманi. Схильнi до провокацiї конфлiктiв.";
                }
                else if (i == 3) {
                    if (s <= 7) cout << " Ригiднiсть вiдсутня. Вам властивi легкiсть i гнучкiсть.";
                    else if (s <= 14) cout << " Середнiй рiвень ригiдностi.";
                    else cout << " Сильно виражена ригiднiсть. Вам протипоказанi змiни робочого мiсця та змiни в життi.";
                }
                cout << "\n\n";
            }
            cout << "  ";
            system("pause");
        }
    };

    class MHC_SF_Test : public Test {
    private:
        string qData[14];
        int userAnswers[14];
    public:
        MHC_SF_Test(string name) : Test(name) {
            for (int i = 0; i < 14; i++) userAnswers[i] = 0;
            string questions[14] = {
             " Щастя",
            " Цiкавiсть до життя",
            " Задоволення",
            " Що можете зробити важливий внесок для суспiльства",
            " Належнiсть до певної соцiальної групи (за мiсцем навчання, роботи, проживання)",
            " Що наше суспiльство стає кращим для таких людей, як ви", 
            " Що люди зазвичай хорошi",
            " Що подiї, якi вiдбуваються в суспiльствi мають значення для Вас",
            " Задоволення собою як особистiстю",
            " Що успiшно впораєтесь iз повсякденними обов'язками", 
            " Теплi та довiрливi стосунки з оточуючими",
            " Що у вас є досвiд, який спонукає до самовдосконалення",
            " Впевненiсть у висловлюваннi власних поглядiв",
            " Що маєте мету та сенс життя"
            };
            for (int i = 0; i < 14; i++) 
                qData[i] = questions[i];
        }
        void start() override {
            totalScore = 0;
            for (int i = 0; i < 14; i++) {
                clearScreen();
                drawBlock(12, 1, 56, 3, "Т Е С Т   M H C - S F");
                cout << "\n\n\n  Як часто протягом двох тижнiв Ви вiдчували:\n\n  Питання " << (i + 1) << "/14:\n";
                cout  << qData[i] << "\n\n";
                cout << "  0 - Нiколи              | 1 - 1-2 рази         | 2 -Приблизно 1 раз на тиждень\n";
                cout << "  3 - 2-3 рази на тиждень | 4 - Майже кожен день | 5 - Кожен день\n\n             Ваш вибiр (0-5): ";
                bool validInput = false;
                while (!validInput) {
                    char ch = _getch();
                    if (ch >= '0' && ch <= '5') {
                        int ans = ch - '0';
                        userAnswers[i] = ans;
                        totalScore += ans;
                        validInput = true;
                    }
                }
            }
            printDiagnosis();
        }
    private:
        void printDiagnosis() {
            clearScreen();
            drawBlock(12, 1, 56, 3, "Р Е З У Л Ь Т А Т И   Т Е С Т У   M H C - S F");
            cout << "\n\n\n  Загальна сума балiв: " << totalScore << " з 70 можливих.\n\n";
            int hedonicHigh = 0, hedonicLow = 0;
            int functionHigh = 0, functionLow = 0;
            for (int i = 0; i < 3; i++) {
                if (userAnswers[i] >= 4) hedonicHigh++;
                if (userAnswers[i] <= 1) hedonicLow++;
            }
            for (int i = 3; i < 14; i++) {
                if (userAnswers[i] >= 4) functionHigh++;
                if (userAnswers[i] <= 1) functionLow++;
            }
            cout << "  Категоріальна діагностика:\n";
            if (hedonicHigh >= 1 && functionHigh >= 6) {
                cout << "Діагноз:Процвiтання\n";
                cout << " Ваш психiчний стан характеризується високим рiвнем гедонiчного та соцiального благополуччя.\n";
            }
            else if (hedonicLow >= 1 && functionLow >= 6) {
                cout << " Діагноз:Пригнічення\n";
                cout << " Спостерiгається зниження емоцiйного та соцiального функцiонування. Можлива депресивна симптоматика.\n";
            }
            else {
                cout << " Діагноз:Помірний рівень психологічного здоров'я\n";
                cout << " Ви не знаходитесь у станi пригнiчення, але й не досягли повного процвiтання.\n";
            }
            cout << "\n  ";
            system("pause");
        }
    };

    class MunsterbergTest : public Test {
    private:
        string validWords[24];
        string textRows[16];
    public:
        MunsterbergTest(string name) : Test(name) {
            string words[24] = {
                "сонце", "район", "новина", "факт", "екзамен", "прокурор", "теорія", "хокей",
                "телевізор", "театр", "мислення", "радість", "народ", "репортаж", "конкурс", "особистість",
                "плавання", "комедія", "плавець", "лабораторія", "основа", "відчай", "психіатрія", "музика"
            };
            for (int i = 0; i < 24; i++) validWords[i] = words[i];
            textRows[0] = "Бсонцеюьвлаоугкщрайонджщхрнекановиназшо";
            textRows[1] = "ркеанппрмфактлдопншкгнекзаменитропаьлпак";
            textRows[2] = "прокурортьбюмсвігмваеутеоріяьбюжєщшуцівах";
            textRows[3] = "йцхокеймавнекротелевізормсавіфячйцуздлпраи";
            textRows[4] = "тмтеатрджєбютьмимисленняхжщлоацфнйимвч";
            textRows[5] = "ртписолдарадістьжюблдшщгнеккуцівхдшгжєд";
            textRows[6] = "шлщнекапмивнароджфлірапвовтсипраовлітсон";
            textRows[7] = "авшрепортажьитсгівминкцертьщшконкурсмтьо";
            textRows[8] = "бюжзєхлбюнпаритмособистістьжєхкцуйфіячву";
            textRows[9] = "фогнетривплаваннятиьлбдюжзщшгнхтьбюимко";
            textRows[10] = "медіятьиіафукерплавецьошлщдзжжєконкурспр";
            textRows[11] = "тимаинекууулслорштслрвшіпшлсидшпсидспад";
            textRows[12] = "пжлабораторіяджщшлгошлщдзжхєїюблгшорпас";
            textRows[13] = "миосноватьбимсчяфіввідчайакуційжєлдоакувеч";
            textRows[14] = "чвмиттьбпсихіатріялджбютиимчсуваекпмузик";
            textRows[15] = "абюжєхїтьиролгнепрайитьек";
        }
        void start() override {
            clearScreen();
            drawBlock(12, 1, 56, 3, "Т Е С Т   М Ю Н С Т Е Р Б Е Р Г А");
            cout << "\n\n\n  Iнструкцiя: Серед буквеного тексту є слова. Знайдiть їх.\n";
            cout << "  Час роботи з бланком - 2 хвилини. Вводьте слова по одному та тиснiть Enter.\n";
            cout << "  [ Щоб завершити тест достроково, натисніть ESC ]\n\n  ";            system("pause");
            clearScreen();
            for (int i = 0; i < 16; i++) cout << "  " << textRows[i] << endl;
            int correctCount = 0, wrongCount = 0;
            bool wordFoundFlags[24] = { false };
            time_t startTime = time(0);
            int timeLimit = 120;
            string input = "";
            while (true) {
                int elapsed = time(0) - startTime;
                int timeLeft = timeLimit - elapsed;
                if (timeLeft <= 0) {
                    cout << "\n\n  [!] ЧАС ВИЙШОВ! Тестування зупинено.\n";
                    Sleep(2000);
                    break;
                }
                cout << "\r  [ Час: " << timeLeft << "с | Знайдено: " << correctCount << " ] Введiть слово: " << input << "          ";
                if (_kbhit()) {
                    char ch = _getch();
                    if (ch == 27) {
                        break;
                    }
                    if (ch == 32 || ch == ' ') {
                        continue; 
                    }
                    if (ch == '\r') { // Enter
                        if (input == "0") break; 

                        if (!input.empty()) {
                            bool found = false;
                            for (int j = 0; j < 24; j++) {
                                if (input == validWords[j] && !wordFoundFlags[j]) {
                                    wordFoundFlags[j] = true;
                                    correctCount++;
                                    found = true;
                                    break;
                                }
                            }
                            if (!found) wrongCount++;
                            cout << "\r                                                                      \r";
                            input = "";
                        }
                    }
                    else if (ch == '\b') {  
                        if (!input.empty()) {
                            input.pop_back();
                            cout << "\r                                                                      \r";
                        }
                    }
                    else { 
                        input += ch;
                    }
                }
                Sleep(50);
            }
            while (_kbhit()) {
                _getch();
            }
                        totalScore = correctCount;
            int missedCount = 24 - correctCount;
            int totalErrors = wrongCount + missedCount;
            clearScreen();
            drawBlock(12, 1, 56, 3, "Р Е З У Л Ь Т А Т И   М Ю Н С Т Е Р Б Е Р Г А");
            cout << "\n\n\n";
            cout << "  Знайдено правильних слiв: " << correctCount << " з 24\n";
            cout << "  Неправильних слiв (помилки): " << wrongCount << "\n";
            cout << "  Пропущенi слова: " << missedCount << "\n";
            cout << "  Загальна кiлькiсть помилок (n): " << totalErrors << "\n\n";
            float K = (float)correctCount / (totalErrors == 0 ? 1 : totalErrors);
            cout << "  Обсяг уваги: " << (correctCount >= 15 ? "У нормi (бiльше 600 знакiв)" : "Знижений") << "\n";
            cout << "  Концентрацiя уваги (K = C/n): " << K << "\n\n";
            if (totalErrors <= 5) cout << "  Дiагноз : Концентрацiя уваги в нормi (5 та менше помилок).\n";
            else cout << "  Дiагноз : Знижена концентрацiя уваги (бiльше 5 помилок).\n";
            cout << "\n  [ Натиснiть будь-яку клавiшу для повернення в меню ]";
            _getch();
        }
    };

        class CommunicabilityTest : public Test {
        private:
            string qData[9];
        public:
            CommunicabilityTest(string name) : Test(name) {
                string questions[9] = {
                    "Я легко знаходжу спiльну мову з людьми.",
                    "У мене багато знайомих, з якими я охоче зустрiчаюся.",
                    "Я люблю поговорити, iнодi - занадто.",
                    "Я вiльно почуваюся в компанiї малознайомих людей.",
                    "Я шкодував би, якби не мав можливостi спiлкуватися з друзями.",
                    "Коли менi потрiбно щось з'ясувати, я краще запитаю, нiж буду шукати вiдповiдь у книжках, довiдниках.",
                    "Менi вдається внести деяке пожвавлення в нудну компанiю.",
                    "Я розмовляю швидко.",
                    "Коли я надовго вiдiрваний вiд компанiї, менi хочеться з кимось поговорити."
                };
                for (int i = 0; i < 9; i++) qData[i] = questions[i];
            }
            void start() override {
                totalScore = 0;
                for (int i = 0; i < 9; i++) {
                    clearScreen();
                    drawBlock(12, 1, 56, 3, "А Н К Е Т А   К О М У Н I К А Т И В Н О С Т I");
                    cout << "\n\n\n  Питання " << (i + 1) << "/9:\n\n  " << qData[i] << "\n\n";
                    cout << "  Оцiнiть вiд 0 до 4 (де 0 - зовсiм не про мене, 4 - дуже характерно)\n  Ваш вибiр: ";
                    bool validInput = false;
                    while (!validInput) {
                        char ch = _getch();
                        if (ch >= '0' && ch <= '4') {
                            totalScore += (ch - '0');
                            validInput = true;
                        }
                    }
                }
                clearScreen();
                drawBlock(12, 1, 56, 3, "Р Е З У Л Ь Т А Т И   К О М У Н I К А Т И В Н О С Т I");
                cout << "\n\n\n  Загальна сума балiв: " << totalScore << " з 36 можливих.\n\n";
                if (totalScore <= 12) {
                    cout << "  Діагноз: Ви інтроверт\n";
                    cout << "  Бiльше любите самотнiсть, нiж компанiю, орiєнтуєтеся на свої власнi почуття,\n  свiй внутрiшнiй свiт, стриманi, можливо, трохи песимiстичнi.\n";
                }
                else if (totalScore >= 13 && totalScore <= 24) {
                    cout << "  Діагноз: Ви амбіверт\n";
                    cout << "  Для вас характернi спокiйнi, доброзичливi стосунки з людьми, умiння спiлкуватися,\n  вiдповiдальнiсть за свої вчинки.\n";
                }
                else if (totalScore >= 25 && totalScore <= 36) {
                    cout << "  Діагноз: Ви екстраверт\n";
                    cout << "  Для вас характерний оптимiзм, почуття гумору, невимушенiсть у спiлкуваннi\n  як з добре знайомими, так i з незнайомими людьми.\n  Можете бути нестриманим, легковажно ставитися до обов'язкiв.\n";
                }
                cout << "\n  ";
                system("pause");
            }
        };

        class EgoStateTest : public Test {
        private:
            string qData[21];
            int scores[3];
        public:
            EgoStateTest(string name) : Test(name) {
                for (int i = 0; i < 3; i++) scores[i] = 0;
                string questions[21] = {
                    "Менi часом бракує витримки",
                    "Я вмiю приборкати мої бажання, якщо вони менi заважають",
                    "Батьки, як зрiлi люди, повиннi влаштовувати сiмейне життя своїх дiтей",
                    "Я часом перебiльшую свою роль у якихось подiях",
                    "Мене нелегко обдурити",
                    "Менi б сподобалося бути вихователем",
                    "Iнколи менi хочеться попустувати, як маленькому",
                    "Думаю, що я правильно розумiю всi навколишнi подiї",
                    "Кожний повинен виконувати свiй обов'язок",
                    "Часто я роблю не так, як треба, а так, як хочеться",
                    "Приймаючи рiшення, я намагаюся продумати його наслiдки",
                    "Молоде поколiння повинно вчитися у старших, як треба жити",
                    "Я, як i багато хто з людей, буваю вразливим",
                    "Менi вдається бачити в людях бiльше, нiж вони говорять про себе",
                    "Дiти повиннi беззаперечно виконувати вказiвки батькiв",
                    "Я - людина, схильна захоплюватися",
                    "Мiй основний критерiй оцiнки людини - об'єктивнiсть",
                    "Мої погляди непохитнi",
                    "Iнколи я не поступаюся в суперечцi лише тому, що не хочу поступитися",
                    "Правила виправдовують себе лише тодi, коли вони дають користь",
                    "Людина повинна дотримуватись усiх правил, незалежно вiд обставин"
                };
                for (int i = 0; i < 21; i++) qData[i] = questions[i];
            }
            void start() override {
                totalScore = 0;
                for (int i = 0; i < 21; i++) {
                    clearScreen();
                    drawBlock(12, 1, 56, 3, "В И В Ч Е Н Н Я   Е Г О - С Т А Н I В");
                    cout << "\n\n\n  Твердження " << (i + 1) << "/21:\n\n  " << qData[i] << "\n\n";
                    cout << "  Оцiнiть вiд 0 (зовсiм не згоден) до 10 (повнiстю згоден): ";
                    int answer;
                    while (true) {
                        if (!(cin >> answer) || answer < 0 || answer > 10) {
                            cin.clear(); cin.ignore(10000, '\n');
                            cout << "  Помилка! Введiть число вiд 0 до 10: ";
                        }
                        else break;
                    }
                    scores[i % 3] += answer;
                    totalScore += answer;
                }
                printResult();
            }
        private:
            void printResult() {
                EgoScore res[3] = {
                    {'Д', "Дитина", scores[0]},
                    {'З', "Дорослий", scores[1]},
                    {'Б', "Батько", scores[2]}
                };
                for (int i = 0; i < 2; i++) {
                    for (int j = i + 1; j < 3; j++) {
                        if (res[j].score > res[i].score) {
                            EgoScore temp = res[j];
                            res[j] = res[i];
                            res[i] = temp;
                        }
                    }
                }
                string formula = "";
                formula += res[0].letter; formula += res[1].letter; formula += res[2].letter;
                clearScreen();
                drawBlock(12, 1, 56, 3, "Р Е З У Л Ь Т А Т И   Е Г О - С Т А Н I В");
                cout << "\n\n\n";
                for (int i = 0; i < 3; i++) {
                    cout << "  " << res[i].stateName << " (" << res[i].letter << "): " << res[i].score << " балiв\n";
                }
                cout << "\n  Ваша формула соцiальних ролей: " << formula << "\n\n";
                if (formula == "ЗБД") {
                    cout << "  У вас розвинене почуття вiдповiдальностi, ви помiрно iмпульсивнi\n";
                    cout << "  i не схильнi до повчань. Вам можна побажати зберегти цi якостi й надалi.\n";
                    cout << "  Вони допоможуть у будь-якiй справi, пов'язанiй iз спiлкуванням,\n";
                    cout << "  колективною працею, творчiстю.\n";
                }
                else if (formula == "БДЗ") {
                    cout << "  Ця формула може ускладнити життя тому, для кого вона характерна.\n";
                    cout << "  'Батько' з дитячою прямотою 'рiже' щиру правду, не думаючи про наслiдки.\n";
                    cout << "  Але й тут немає причин засмучуватися. Якщо вас не приваблює органiзаторська\n";
                    cout << "  робота й галасливi компанiї, то все гаразд. Якщо ж нi, i ви захочете\n";
                    cout << "  перемiстити своє 'Б' нижче, то це цiлком можливо.\n";
                }
                if (res[0].letter == 'Б' && formula != "БДЗ") {
                    cout << "  Якщо 'Б' на першому мiсцi - справа гiрша. Категоричнiсть та\n";
                    cout << "  самовпевненiсть протипоказанi педагоговi, органiзаторовi - усiм тим,\n";
                    cout << "  хто має справу переважно з людьми, а не з машинами.\n";
                }
                else if (res[0].letter == 'Д') {
                    cout << " 'Д' на першому мiсцi - цiлком прийнятний варiант, скажiмо,\n";
                    cout << "  для наукової роботи. А. Ейнштейн жартiвливо пояснив свої успiхи тим,\n";
                    cout << "  що вiн розвивався повiльно й замислювався над питаннями лише тодi,\n";
                    cout << "  коли iншi вже переставали думати. Але якщо дитяча безпосереднiсть\n";
                    cout << "  заважає справi, необхiдно контролювати свої емоцiї.\n";
                }
                cout << "\n  ";
                system("pause");
            }
        };

        int main() {
            SetConsoleCP(1251);
            SetConsoleOutputCP(1251);
            system("color B0");
            LockConsoleWindow();
            while (true) {
                clearScreen();
                drawBlock(12, 2, 56, 3, "  П С И Х О Л О Г І Ч Н І  Т Е С Т И  ");
                drawBlock(12, 7, 25, 3, "[1] Тести з вибором ");
                drawBlock(43, 7, 25, 3, "[2] Тести з вводом ");
                gotoxy(23, 13);
                cout << "[3] - Переглянути історію тестувань";
                gotoxy(23, 14);
                cout << "[0] - Вихід з програми";
                gotoxy(23, 16);
                cout << "Натисніть цифру(1, 2, 3 або 0) : ";
                char choice = _getch();
                Test* test = nullptr;
                if (choice == '1') {
                    clearScreen();
                    drawBlock(12, 2, 56, 3, "Т Е С Т И  З  В И Б О Р О М  В І Д П О В І Д Е Й ");
                    drawBlock(12, 7, 56, 3, "1. Тест Г. Айзенка");
                    drawBlock(12, 11, 56, 3, "2. Тест 'Стабільність психічного здоров’я'");
                    drawBlock(12, 15, 56, 3, "3. Анкета вивчення комунікативності");
                    gotoxy(23, 20);
                    cout << "0. Повернутися назад | Ваш вибір: ";
                    char subChoice = _getch();
                    if (subChoice == '1') {
                        test = new EysenckTest("Тест Г. Айзенка");
                    }
                    else if (subChoice == '2') {
                        test = new MHC_SF_Test("Тест MHC-SF");
                    }
                    else if (subChoice == '3') {
                        test = new CommunicabilityTest("Анкета вивчення комунікативності");
                    }
                }
                else if (choice == '2') {
                    clearScreen();
                    drawBlock(12, 2, 56, 3, "Т Е С Т И  З  В В Е Д Е Н Н Я М  В Р У Ч Н У  ");
                    drawBlock(12, 7, 56, 3, "1. Тест Мюнстерберга ");
                    drawBlock(12, 12, 56, 3, "2. Тест 'Вивчення Его-станів' ");
                    gotoxy(23, 17);
                    cout << "0. Повернутися назад | Ваш вибір: ";
                    char subChoice = _getch();
                    if (subChoice == '1') {
                        test = new MunsterbergTest("Тест Мюнстенберга");
                    }
                    else if (subChoice == '2') {
                        test = new EgoStateTest("Тест 'Вивчення Его-станів'");
                    }
                }
                else if (choice == '3') {
                    LoadFromBinary();
                    continue;
                }
                else if (choice == '0') {
                    break;
                }
                if (test != nullptr) {
                    test->start();
                    SaveToBinary(test->getName().c_str(), test->getScore());
                    delete test;
                }
            }
            return 0;
        }