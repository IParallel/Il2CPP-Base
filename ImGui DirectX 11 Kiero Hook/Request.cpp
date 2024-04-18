#include "Request.h"
#include "xorstr.h"
#include <iostream>
bool Request::ValidateKey(std::string key)
{
    try {
        nlohmann::json j;

        j[XorStr("Hwid")] = get_hwid();
        j[XorStr("Key")] = key.c_str();
        j[XorStr("Username")] = "";
        j[XorStr("Password")] = "";
        j[XorStr("MS")] = true;

        std::string data = j.dump(4);
        //std::cout << data << "\n";
        //std::cout << apiLink << "\n";


        cpr::Response r = cpr::Post(cpr::Url{ apiLink + XorStr("/LimboniaKeys/verify-key") },
            cpr::Body{ data },
            cpr::Header{ {XorStr("Content-Type"), XorStr("application/json")}, { XorStr("User-Agent"), XorStr("Limbonia") } }
        );


        if (r.status_code != 200)
            return false;

        nlohmann::json response = nlohmann::json::parse(r.text);
        //std::cout << response.dump(4) << "\n";
        bool verified = response[XorStr("verified")].get<bool>();

        if (!verified)
            return false;

        timeLeft = response[XorStr("expireTime")].get<int>();
        //std::cout << timeLeft << "\n";
        return true;
    }
    catch (...) {
        return false;
    }

}

void Request::SanityCheck()
{
    currentThread = std::thread([this]() {
        while (true)
        {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            timeLeft--;
            //std::cout << timeLeft << "\n";
            if (timeLeft <= 0)
                exit(0);
        }
    });
    currentThread.detach();
}


std::string Request::GetTimeLeft()
{
    return std::string();
}
