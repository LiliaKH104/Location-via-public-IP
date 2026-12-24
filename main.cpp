#include <iostream>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

size_t WriteCallback(void* contents, size_t size, size_t nmemb, string* output) {
    size_t totalSize = size * nmemb;
    output->append((char*)contents, totalSize);
    return totalSize;
}

string makeRequest(string url) {
    CURL* curl = curl_easy_init();
    string response;

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

        CURLcode result = curl_easy_perform(curl);

        if (result != CURLE_OK) {
            cerr << "Request failed: " << curl_easy_strerror(result) << endl;
            response = "";
        }

        curl_easy_cleanup(curl);
    }

    return response;
}

void findLocation(string ip) {
    string url = "http://ip-api.com/json/" + ip +
        "?fields=status,message,query,country,countryCode,region,regionName,city,lat,lon,timezone,isp,org";

    string response = makeRequest(url);

    if (response.empty()) {
        cout << "Could not retrieve location information." << endl;
        return;
    }

    try {
        json data = json::parse(response);

        if (data.value("status", string("fail")) != "success") {
            cout << "API Error: "
                 << data.value("message", "Unknown error") << endl;
            return;
        }

        cout << "\n========== IP LOCATION ==========\n";

        cout << "IP Address: " << data.value("query", "Unknown") << endl;
        cout << "Country: " << data.value("country", "Unknown") << endl;
        cout << "Country Code: " << data.value("countryCode", "Unknown") << endl;
        cout << "Region: " << data.value("regionName", "Unknown") << endl;
        cout << "Region Code: " << data.value("region", "Unknown") << endl;
        cout << "City: " << data.value("city", "Unknown") << endl;
        cout << "ISP: " << data.value("isp", "Unknown") << endl;
        cout << "Organization: " << data.value("org", "Unknown") << endl;
        cout << "Latitude: " << data.value("lat", 0.0) << endl;
        cout << "Longitude: " << data.value("lon", 0.0) << endl;
        cout << "Timezone: " << data.value("timezone", "Unknown") << endl;

        cout << "=================================\n";
    }
    catch (json::exception& e) {
        cout << "Error processing JSON: " << e.what() << endl;
    }
}

int main() {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    int choice;
    string ip;

    while (true) {
        cout << "\n========== IP LOCATION FINDER ==========\n";
        cout << "1. Find my location\n";
        cout << "2. Find location by IP address\n";
        cout << "3. Exit\n";
        cout << "Choose: ";

        if (!(cin >> choice)) {
            cout << "Invalid input.\n";
            break;
        }

        if (choice == 1) {
            string response = makeRequest("https://api.ipify.org");

            if (response.empty()) {
                cout << "Could not detect your public IP.\n";
            }
            else {
                cout << "\nYour public IP: " << response << endl;
                findLocation(response);
            }
        }
        else if (choice == 2) {
            cout << "Enter public IP address: ";
            cin >> ip;
            findLocation(ip);
        }
        else if (choice == 3) {
            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    curl_global_cleanup();

    return 0;
}
