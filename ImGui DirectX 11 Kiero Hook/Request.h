#pragma once
#include <cpr/cpr.h>
#include "skCrypt.h"
#include "json.h"
#include <xorstr.h>
#include <atlsecurity.h>
#include <iostream>

struct TimeComponents {
	int days;
	int hours;
	int minutes;
	int seconds;
};

class Request
{
private:
	std::string apiLink = skCrypt("https://keytale.cloud/api").decrypt();
	//std::string apiLink = skCrypt("http://localhost:5010/api").decrypt();
	int timeLeft;
	std::thread currentThread;

public:
	std::string logged;
	bool ValidateKey(std::string key);
	std::string GetTimeLeft();

	std::string checksum()
	{
		auto exec = [&](const char* cmd) -> std::string
			{
				uint16_t line = -1;
				std::array<char, 128> buffer;
				std::string result;
				std::unique_ptr<FILE, decltype(&_pclose)> pipe(_popen(cmd, "r"), _pclose);
				if (!pipe) {
					throw std::runtime_error(XorStr("popen() failed!"));
				}

				while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
					result = buffer.data();
				}
				return result;
			};

		char rawPathName[MAX_PATH];
		GetModuleFileNameA(NULL, rawPathName, MAX_PATH);

		return exec(("certutil -hashfile \"" + std::string(rawPathName) + XorStr("\" MD5 | find /i /v \"md5\" | find /i /v \"certutil\"")).c_str());
	}

	void SanityCheck();

	std::string get_hwid() {
		ATL::CAccessToken accessToken;
		ATL::CSid currentUserSid;
		if (accessToken.GetProcessToken(TOKEN_READ | TOKEN_QUERY) &&
			accessToken.GetUser(&currentUserSid))
			return std::string(CT2A(currentUserSid.Sid()));
		return "none";
	}

	TimeComponents GetExpiryTime()
	{
		auto star_time = std::time(0);
		auto time_left = timeLeft - star_time;

		int days = time_left / (60 * 60 * 24);
		time_left = time_left % (60 * 60 * 24);

		int hours = time_left / (60 * 60);
		time_left = time_left % (60 * 60);

		int minutes = time_left / 60;
		time_left = time_left % 60;

		int seconds = time_left;

		return TimeComponents(days, hours, minutes, seconds);
	}

	void error(std::string message) {
		system(("start cmd /C \"color b && title Error && echo " + message + " && timeout /t 5\"").c_str());
		__fastfail(0);
	}
};

inline Request auth = Request();