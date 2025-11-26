#ifndef SQL_H
#define SQL_H

#include <mariadb/conncpp.hpp>
#include <string>
#include <map>

//#include "core.h"

class client;
class tariff;
class tariffForTraffic;
class tariffForMonth;

class TSqlObject {

private:
    sql::Driver * sqlDriver;
    std::unique_ptr<sql::Connection> sqlConnection;

public:

    bool sqlConnect();
    void sqlClearTable (std::string tableName);
    void sqlSave(std::map<std::string, client>& clients, std::string tableName);
    void sqlLoad(std::map<std::string, client>& clients, std::string tableName);

    // void sqlInsertVPD (std::vector<TPack>&, int);
    // void sqlSelectIntervalVPD (QDateTime, QDateTime, std::vector<std::vector<TPack>>&, int);

};

int createTarification(tariff* clientTariff);


#endif // SQL_H
