#include "utils.hpp"

#include <cstdlib>
#include <cstdio>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <iostream>


std::string get_date_from_log(std::string str) {
    size_t t = str.find(',');

    if (t == std::string::npos)
        return str;

    return str.substr(0, t);
}


std::string get_temp_from_log(std::string str) {
    size_t pos = str.find(':');

    if (pos == std::string::npos)
        return "0";

    return str.substr(pos + 1);
}


size_t get_period_val(Period per) {

    if (per == Hour) {
        return 60 * 60;
    }
    else if (per == Day) {
        return 60 * 60 * 24;
    }
    else if (per == Month) {
        return 60 * 60 * 24 * 30;
    }
    else if (per == Year) {
        return 60 * 60 * 24 * 365;
    }

    return 0;
}


bool is_diff_more(time_t t1, time_t t2, Period per) {

    time_t diff = (t1 > t2) ? (t1 - t2) : (t2 - t1);

    return diff > (time_t)get_period_val(per);
}


double get_avg_temp(std::ifstream& file,
                    time_t loc_time,
                    Period per) {

    std::string str;

    double temp = 0.0;
    size_t cnt = 0;

    while (std::getline(file, str)) {

        if (str.empty())
            continue;

        std::string date = get_date_from_log(str);

        char* end_ptr = NULL;
        time_t saved_time = (time_t)strtoll(
            date.c_str(), &end_ptr, 10
        );

        if (end_ptr == date.c_str() || *end_ptr != '\0')
            continue;

        if (!is_diff_more(loc_time, saved_time, per)) {

            std::string temperature = get_temp_from_log(str);

            char* temp_end = NULL;
            double value = strtod(
                temperature.c_str(), &temp_end
            );

            if (temp_end != temperature.c_str()) {
                temp += value;
                cnt++;
            }
        }
    }

    if (cnt == 0)
        return 0.0;

    return temp / cnt;
}


time_t get_local_time() {
    return time(NULL);
}


void remove_out_of_period_and_add(std::string path,
                                  time_t loc_time,
                                  double temp,
                                  Period per) {

    std::string tmp_path = path + ".tmp";

    std::ifstream input(path.c_str());
    std::ofstream output(tmp_path.c_str());

    std::string str;

    while (std::getline(input, str)) {

        if (str.empty())
            continue;

        std::string date = get_date_from_log(str);

        char* end_ptr = NULL;

        time_t saved_time = (time_t)strtoll(
            date.c_str(), &end_ptr, 10
        );

        if (end_ptr == date.c_str() || *end_ptr != '\0')
            continue;

        if (!is_diff_more(loc_time, saved_time, per)) {
            output << str << '\n';
        }
    }

    output << loc_time << ",  Temp: "
           << std::fixed << std::setprecision(2)
           << temp << '\n';

    input.close();
    output.close();

    std::remove(path.c_str());

    std::rename(tmp_path.c_str(), path.c_str());
}
