#include "Config.h"
#include "WinDurango.h"

std::string jsonTemplate = R"({
    "gamertag": "Durangler",
    "gamerscore": 0,
    "keyboard": {
        "WM": 87,
        "AM": 65,
        "SM": 83,
        "DM": 68,
        "A": 90,
        "B": 88,
        "X": 67,
        "Y": 86,
        "Up": 26,
        "Down": 28,
        "Left": 25,
        "Right": 27,
        "Menu": 13,
        "View": 27,
        "LeftThumb": 160,
        "RightThumb": 161,
        "LeftShoulder": 162,
        "RightShoulder": 163,
        "LeftTrigger": 1,
        "RightTrigger": 2
    },
    "fpsLimit": 60
})";

bool wd::common::Config::parse()
{
    try
    {
        /**
         * @brief Check if the file exists, and read the config, 
         * if it doesnt exist, then use the template.
         * @note oop, forgot to open it - CT5
         */
        if (!pDirectory->fileExists("winDurango.json")) {
            pFile = pDirectory->createFile("winDurango.json");
            pFile->open();
            pFile->write(jsonTemplate);
        } else {
            pFile = pDirectory->createFile("winDurango.json");
            pFile->open();
        }
        
        std::string jsonData = pFile->read();
        data = nlohmann::json::parse(jsonData);

        /**
         * @note There's probably a better way to do this, but I don't know of one - CT5
         */
        if (!data.contains("gamertag") || !data["gamertag"].is_string() ||
            !data.contains("gamerscore") || !data["gamerscore"].is_number_integer() ||
            !data.contains("fpsLimit") || !data["fpsLimit"].is_number_integer() ||
            !data.contains("keyboard") || !data["keyboard"].is_object() ||
            !data["keyboard"].contains("WM") || !data["keyboard"]["WM"].is_number_integer() ||
            !data["keyboard"].contains("AM") || !data["keyboard"]["AM"].is_number_integer() ||
            !data["keyboard"].contains("SM") || !data["keyboard"]["SM"].is_number_integer() ||
            !data["keyboard"].contains("DM") || !data["keyboard"]["DM"].is_number_integer() ||
            !data["keyboard"].contains("A") || !data["keyboard"]["A"].is_number_integer() ||
            !data["keyboard"].contains("B") || !data["keyboard"]["B"].is_number_integer() ||
            !data["keyboard"].contains("X") || !data["keyboard"]["X"].is_number_integer() ||
            !data["keyboard"].contains("Y") || !data["keyboard"]["Y"].is_number_integer() ||
            !data["keyboard"].contains("Up") || !data["keyboard"]["Up"].is_number_integer() ||
            !data["keyboard"].contains("Down") || !data["keyboard"]["Down"].is_number_integer() ||
            !data["keyboard"].contains("Left") || !data["keyboard"]["Left"].is_number_integer() ||
            !data["keyboard"].contains("Right") || !data["keyboard"]["Right"].is_number_integer() ||
            !data["keyboard"].contains("Menu") || !data["keyboard"]["Menu"].is_number_integer() ||
            !data["keyboard"].contains("View") || !data["keyboard"]["View"].is_number_integer() ||
            !data["keyboard"].contains("LeftThumb") || !data["keyboard"]["LeftThumb"].is_number_integer() ||
            !data["keyboard"].contains("RightThumb") || !data["keyboard"]["RightThumb"].is_number_integer() ||
            !data["keyboard"].contains("LeftShoulder") || !data["keyboard"]["LeftShoulder"].is_number_integer() ||
            !data["keyboard"].contains("RightShoulder") || !data["keyboard"]["RightShoulder"].is_number_integer() ||
            !data["keyboard"].contains("LeftTrigger") || !data["keyboard"]["LeftTrigger"].is_number_integer() ||
            !data["keyboard"].contains("RightTrigger") || !data["keyboard"]["RightTrigger"].is_number_integer())
        {
            WinDurango::GetInstance()->log.Warn("WinDurango::Common::Config", "Invalid Config File");
            data = nlohmann::json::parse(jsonTemplate);
        }
        return true;
    }
    catch (const std::exception &e)
    {
        return false;
    }
    catch (...)
    {
        return false;
    }
}

const nlohmann::json& wd::common::Config::jsonData() 
{ 
    return data; 
}

const nlohmann::json &wd::common::Config::operator[](std::string node)
{
    return data[node];
}
