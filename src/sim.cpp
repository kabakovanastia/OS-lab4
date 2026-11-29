#include "lib/my_serial.hpp"
#include "lib/utils.hpp"

#include <iostream>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <unistd.h>


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


#ifdef __APPLE__
    std::string PORT = "/dev/ttys002";
#elif defined(__linux__)
    std::string PORT = "/dev/pts/5";
#else
    std::string PORT = "COM3";
#endif


double temp(double month, double day, double sec) {

    double t = month + (day + sec / (24 * 60 * 60)) / 30;

    return -std::cos(t * M_PI / 6) * 17
           + 4
           - std::cos(t * M_PI * 60) * 2;
}


int main(int argc, char** argv) {

    std::string port = PORT;

    if (argc > 1)
        port = argv[1];

    cplib::SerialPort sp(
        port,
        cplib::SerialPort::BAUDRATE_115200
    );

    if (!sp.IsOpen()) {

        std::cout << "Can't open: "
                  << port << std::endl;

        return -1;
    }


    std::string str;

    for (;;) {

        time_t t = time(NULL);

        struct tm* tt = localtime(&t);

        if (tt == NULL)
            continue;

        double month = tt->tm_mon;
        double day = tt->tm_mday;

        double seconds =
            tt->tm_hour * 60 * 60
            + tt->tm_min * 60
            + tt->tm_sec;


        double temperature = temp(
            month,
            day,
            seconds
        );


        std::ostringstream output;

        output << std::fixed
               << std::setprecision(2)
               << temperature;

        str = output.str();

        sp << str;

        std::cout << str << std::endl;

        sleep(1);
    }


    return 0;
}
