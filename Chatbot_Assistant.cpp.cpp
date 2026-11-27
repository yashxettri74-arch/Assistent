// Chatbot_Assistant.cpp.cpp : This file contains the 'main' function. Program execution begins and ends there.

# include<iostream>
<<<<<<< HEAD
#include <iomanip>
#include <sstream>
=======
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949
#include <fstream>
# include<string>
# include<algorithm>
#include <cctype>
#include<unordered_map>
#include <limits>
#include <windows.h>
#include <SAPI.h>
#pragma warning(disable:4996)
#include <sphelper.h>
#pragma warning(default:4996)
#pragma comment(lib, "sapi.lib")

#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

using namespace std;
// Write Callback starts here
size_t WriteCallback(void* contents, size_t size, size_t nmemb, string* output)
{
    output->append((char*)contents, size * nmemb);
    return size * nmemb;
}

// Voice variables
ISpVoice* pVoice = NULL;

bool InitializeVoice()
{
    HRESULT hr = CoCreateInstance(
        CLSID_SpVoice,
        NULL,
        CLSCTX_ALL,
        IID_ISpVoice,
        (void**)&pVoice);

<<<<<<< HEAD
   // cout << "HRESULT = " << hex << hr << endl;
=======
    cout << "HRESULT = " << hex << hr << endl;
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949

    return SUCCEEDED(hr);
}
//Female voice initialization
bool SetFemaleVoice()
{
    IEnumSpObjectTokens* pEnum = NULL;
    ISpObjectToken* pToken = NULL;

    HRESULT hr = SpEnumTokens(
        SPCAT_VOICES,
        L"Gender=Female",
        NULL,
        &pEnum);

    if (FAILED(hr))
        return false;

    ULONG count = 0;
    pEnum->GetCount(&count);

    if (count == 0)
    {
        pEnum->Release();
        return false;
    }

    pEnum->Next(1, &pToken, NULL);

    hr = pVoice->SetVoice(pToken);

    pToken->Release();
    pEnum->Release();

    return SUCCEEDED(hr);
}


//=========================
// Speak Function
//=========================

void Speak(string text)
{
    if (pVoice == NULL)
        return;

    wstring wtext(text.begin(), text.end());

    pVoice->Speak(
        wtext.c_str(),
        SPF_ASYNC,
        NULL);
}

//=========================
// Close Voice
//=========================

void CloseVoice()
{
    if (pVoice)
    {
        pVoice->Release();
        pVoice = NULL;
    }
}
class Assistant
{
private:
    string owner_name;

public:
    void AskIdentity()
    {
        cout << "Who are you?" << endl;
        Speak("First tell me, who are you");

        getline(cin, owner_name);

        transform(owner_name.begin(), owner_name.end(),
            owner_name.begin(), ::tolower);

<<<<<<< HEAD
        if (owner_name == "its groupgpt" ||
            owner_name == "groupgpt" ||
			owner_name == "xoxo" ||
            owner_name == "i am groupgpt")
=======
        if (owner_name == "its yash" ||
            owner_name == "yash" ||
            owner_name == "i am yash")
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949
        {
            cout << "hii ... Tell me what's in your mind?" << endl;
            Speak("oh hii  Now tell me what's in your mind.");
        }
        else
        {
            cout << "Nice to meet you!\n But you are not Authorize persone" << endl;
            Speak("Nice to meet you!\n But you are not Authorize persone");


            CloseVoice();
            CoUninitialize();
            exit(0);


        }
    }
};


// Function to get weather
class Weather
{
public:
    string GetWeather(string city)
    {
        CURL* curl = curl_easy_init();

        if (!curl)
        {
            return "Unable to start CURL.";
        }

        string response;

        // Put your NEW API key here
        string apiKey = "963481532f15b159f5bc5a5b570b333c";

        // Build URL
        string url =
            "https://api.openweathermap.org/data/2.5/weather?q="
            + city +
            "&appid="
            + apiKey +
            "&units=metric";

        // Set URL
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

        // Receive server response
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        // Prevent the program from hanging forever
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

        // Perform request
        CURLcode result = curl_easy_perform(curl);

        if (result != CURLE_OK)
        {
            string error =
                string("CURL Error: ") +
                curl_easy_strerror(result);

            curl_easy_cleanup(curl);

            return error;
        }

        // Get HTTP status code
        long responseCode = 0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &responseCode);

        curl_easy_cleanup(curl);

        // Check HTTP response
        if (responseCode != 200)
        {
            try
            {
                json errorJson = json::parse(response);

                if (errorJson.contains("message"))
                {
                    return "Weather API error: " +
                        errorJson["message"].get<string>();
                }
            }
            catch (...)
            {
                // Ignore JSON error and return generic message
            }

            return "Weather server returned error code: " +
                to_string(responseCode);
        }

        // Parse JSON safely
        try
        {
            json weather = json::parse(response);

            if (!weather.contains("main"))
            {
                return "Weather data is missing temperature information.";
            }

            if (!weather["main"].contains("temp"))
            {
                return "Temperature information is missing.";
            }

            if (!weather.contains("weather") ||
                weather["weather"].empty())
            {
                return "Weather description is missing.";
            }

<<<<<<< HEAD
            float temperature =
                weather["main"]["temp"].get<double>();

            float feelsLike =
=======
            double temperature =
    weather["main"]["temp"].get<double>();

double feelsLike =
    weather["main"]["feels_like"].get<double>();

int humidity =
    weather["main"]["humidity"].get<int>();

string description =
    weather["weather"][0]["description"].get<string>();

<<<<<<< HEAD
            ostringstream output;

            output << fixed << setprecision(0);

            output << "Today's weather in " << city
                << " is " << temperature
                << " degree Celsius with " << description
                << ". Feels like " << feelsLike
                << " degree Celsius. Humidity is "
                << humidity << " percent.";

            return output.str();
=======
            return "Today's weather in " + city +
                " is " +
                to_string(temperature) +
                " degree Celsius with " +
                description +
                ". Feels like " +
                to_string(feelsLike) +
                " degree Celsius. Humidity is " +
                to_string(humidity) +
                " percent.";
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949
        }
        catch (const json::exception& e)
        {
            return string("Weather data error: ") + e.what();
        }
        catch (const exception& e)
        {
            return string("Error: ") + e.what();
        }
        catch (...)
        {
            return "Unknown error while processing weather data.";
        }
    }
};


class MemoryManager
{
private:
    string fileName = "memory.txt";

public:

    void AskToRemember()
    {
        string choice;
        string information;

        cout << "Assistant: Sure! Tell me what you want to say.\n";
        Speak("Sure. Tell me what you want to say.");

        getline(cin, information);

        cout << "Assistant: Do you want me to remember this for future conversations? (yes/no)\n";
        Speak("Do you want me to remember this for future conversations?");

        getline(cin, choice);

        transform(choice.begin(), choice.end(),
            choice.begin(), ::tolower);

        if (choice == "yes")
        {
            SaveMemory(information);

            cout << "Assistant: Done. I'll remember it.\n";
            Speak("Done. I will remember it.");
        }
        else
        {
            cout << "Assistant: Okay. I won't save it.\n";
            Speak("Okay. I won't save it.");
        }
    }
    void LoadMemory()
    {
        fstream file("memory.txt", ios::in);
        string line;

        while (getline(file, line))
        {
            cout << line << endl;
            Speak(line);
            Speak("this is what you told me to remember");
        }

        file.close();
    }
    void editMemory()
    {
        string newMemory;
        cout << "Assistant: What would you like to change your memory to?\n";
        Speak("What would you like to change your memory to?");
        getline(cin, newMemory);
        fstream file("memory.txt", ios::out | ios::trunc);
        file << newMemory << endl;
        file.close();
        cout << "Assistant: Memory updated.\n";
        Speak("Memory updated.");
    }
    void deleteMemory()
    {
        fstream file("memory.txt", ios::trunc);
        file.close();
        cout << "Assistant: Memory cleared.\n";
        Speak("Memory cleared.");
    }

private:

    void SaveMemory(string text)
    {
        ofstream file(fileName, ios::app);

        if (file.is_open())
        {
            file << text << endl;
            file.close();
        }
    }
};
class ChatBot
{
public:
    void Greeting()
    {
        cout << "hay dear, how can i help you\n";
        Speak("hay dear, how can i help you");
    }

    void Goodbye()
    {
        cout << "ok, bye\n";
        Speak("ok, bye");
    }

    void Name()
    {
<<<<<<< HEAD
        cout << "I am your personal assistant\n";
        Speak("i am your personal assistant");
=======
        cout << "i am hinata your personal assistant\n";
        Speak("i am hinata your personal assistant");
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949
    }

    void Age()
    {
<<<<<<< HEAD
        cout << "I am a personal assistant, so i don't have an age\n";
=======
        cout << "i am a personal assistant, so i don't have an age\n";
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949
        Speak("i am a personal assistant, so i don't have an age");
    }

    void Gender()
    {
<<<<<<< HEAD
        cout << "I am a assistent, I have not define gender However you make me like a female\n";
=======
        cout << "i am a assistent, I have not define gender However you make me like a female\n";
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949
        Speak("i am a assistent, I have not define gender However you make me like a female");
    }

    void FavoriteColor()
    {
<<<<<<< HEAD
        cout << "I am a assistent,there no one favourite However thinking like human it is pink\n";
        Speak("I am a assistent,there no one favourite However thinking like human it is pink");
=======
        cout << "i am a assistent,there no one favourite However thinking like human it is pink\n";
        Speak("i am a assistent,there no one favourite However thinking like human it is pink");
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949
    }

    void FavoriteFood()
    {
<<<<<<< HEAD
        cout << "ohh,The reality is I am a AI assistent, so don't have any favorite food, but i thought chocolate is too delicious\n";
=======
        cout << "ohh,THe reality is I am a AI assistent, so don't have any favorite food, but i thought chocolate is too delicious\n";
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949
        Speak("ohh,The reality is I am a AI assistent, so don't have any favorite food, but i thought chocolate is too delicious");
    }

    void HowAreYou()
    {
        cout << "i am pretty cute, what about you?\n";
        Speak("i am pretty cute, what about you?");
    }
};

int main()
{
    curl_global_init(CURL_GLOBAL_DEFAULT);

    HRESULT hr = CoInitialize(NULL);

    if (!InitializeVoice())
    {
        cout << "Voice initialization failed!\n";
        return 1;
    }

    SetFemaleVoice();

    Speak("Hello This is a varification test .");



    unordered_map<string, string> memory;
    string user_input;



    //turning user input into lowercase
    transform(user_input.begin(), user_input.end(), user_input.begin(), ::tolower);
    //welcome message for the bot
    string owner_name;

    Assistant assistant;

    assistant.AskIdentity();


    //our chat functionality
    Weather weather;
    ChatBot bot;
    MemoryManager memoryHandler;

    while (true)
    {
        cout << "You : ";
        getline(cin, user_input);

        cout << "You : " << user_input << endl;

        transform(
            user_input.begin(),
            user_input.end(),
            user_input.begin(),
            ::tolower);

        if (user_input == "hello" || user_input == "hii" || user_input == "hay" || user_input == "hlw" || user_input == "hlo"
            || user_input == "hi" || user_input == "hellow" || user_input == "hii" || user_input == "hiii" ||
<<<<<<< HEAD
            user_input == "hiiii" || user_input == "hiiiii" || user_input == "hiiiiii" || user_input == "hiiiiiii") {
            cout << "hey dear, how can i help you \n";
            Speak("hey dear, how can i help you");
=======
            user_input == "hiiii" || user_input == "hiiiii" || user_input == "hiiiiii" || user_input == "hiiiiiii"
            || user_input == "hiiiiiiii" || user_input == "hiiiiiiiii" || user_input == "hiiiiiiiiii" || user_input == "hiiiiiiiiiii"
            || user_input == "hiiiiiiiiiiii" || user_input == "hiiiiiiiiiiiii" || user_input == "hiiiiiiiiiiiiii" || user_input == "hiiiiiiiiiiiiiii"
            || user_input == "hiiiiiiiiiiiiiiii" || user_input == "hiiiiiiiiiiiiiiiii" || user_input == "hiiiiiiiiiiiiiiiiii" || user_input == "hiiiiiiiiiiiiiiiiiii"
            || user_input == "hlo hinata" || user_input == "hii hinata" || user_input == "hello hinata" || user_input == "hay hinata" || user_input == "hlw hinata"
            || user_input == "hi hinata") {
            cout << "hay dear, how can i halp you \n";
            Speak("hay dear, how can i halp you");
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949

        }
        else if (user_input == "break" || user_input == "stop" || user_input == "exit") {
            bot.Goodbye();
            break;
        }
        else if (user_input == "weather")

        {
            string city;

            cout << "enter city name which do you want to know\n";
            Speak("enter city name which do you want to know");
            getline(cin, city);
            string result = weather.GetWeather(city);


            cout << "It is: " << result << endl;
            Speak(result);
        }
        else if (user_input == "how are you" || user_input == "are you ok" || user_input == "what happen") {
            cout << "i am prity cute , what about you";
            Speak("i am prity cute , what about you");

        }
        else if (user_input == "bye" || user_input == "see you" || user_input == "see you later" || user_input == "cls" || user_input == "clear") {
            bot.Goodbye();
            break;

        }
        else if (user_input == "what is your name" || user_input == "your name" ||
            user_input == "who are you" || user_input == "tell me about yourself"
            || user_input == "who are you?") {
            bot.Name();

        }
        else if (user_input == "what is your age" || user_input == "your age" || user_input == "how old are you") {
            bot.Age();
        }
        else if (user_input == "what is your gender" || user_input == "your gender" || user_input
            == "are you male or female") {
            bot.Gender();
        }
        else if (user_input == "what is your favourite color" || user_input == "your favourite color" || user_input == "favourite color") {
            bot.FavoriteColor();
        }
        else if (user_input == "what is your favourite food" || user_input == "your favourite food" || user_input == "favourite food") {
            bot.FavoriteFood();
        }
        else if (user_input == "can you save this ini" || user_input == "" || user_input == "") {
        }

        else if (user_input == "can i tell you something" ||
            user_input == "can i tell you" ||
            user_input == "can i say something")
        {
            memoryHandler.AskToRemember();
        }
        else if (user_input == "show my memories" ||
<<<<<<< HEAD
			user_input == "show my memory" ||
			user_input == "show me memories" ||
=======
>>>>>>> dd284189cd08bf26c092ae8185b5fdd33b593949
            user_input == "show memory" ||
            user_input == "what do you remember")
        {
            memoryHandler.LoadMemory();
        }
        else if (user_input == "edit memory" ||
            user_input == "change memory" ||
            user_input == "update memory")
        {
            memoryHandler.editMemory();
        }
        else if (user_input == "clear memory" ||
            user_input == "delete memory" ||
            user_input == "forget everything")
        {
            memoryHandler.deleteMemory();
        }


    }

    curl_global_cleanup();
    CloseVoice();
    CoUninitialize();

}
