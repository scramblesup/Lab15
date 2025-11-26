#include <string>
#include <iomanip>
#include <iostream>

#include "sql.h"
#include "core.h"

bool TSqlObject::sqlConnect() {

    try {

        sqlDriver = sql::mariadb::get_driver_instance();
        sql::SQLString url("jdbc:mariadb://localhost:3306/Lab15db");
        sql::Properties properties({{"user", "roman"}, {"password", "0o9i8u7y"}});

        sqlConnection = std::unique_ptr<sql::Connection>(sqlDriver->connect(url, properties));
        sqlConnection->setSchema("Lab15db");
    }
    catch (sql::SQLException& ex) {
        std::cerr << " Error " << ex.what() << std::endl;
        std::cerr << " Error code  " << ex.getErrorCode() << std::endl;
        return false;
    }
    return true;
}

void TSqlObject::sqlClearTable(std::string tableName) {

    try {
        std::unique_ptr<sql::Statement> sqlStatement(sqlConnection->createStatement());
        sql::SQLString ss("delete from " + tableName);
        sqlStatement->execute (ss);
    }
    catch (sql::SQLException& ex) {
        std::cerr << " Error " << ex.what() << std::endl;
        std::cerr << " Error code  " << ex.getErrorCode() << std::endl;
    }
}

void TSqlObject::sqlSave(std::map<std::string, client>& clients, std::string tableName) {

    sqlClearTable(tableName);

    for(auto i = clients.begin(); i != clients.end(); i++) {

        try {
            sql::SQLString ss("insert into " + tableName + " (name, password, tconsumed, tarification, type, costPerMb, discount, monthlyFee, tincluded) values (?, ?, ?, ?, ?, ?, ?, ?, ?)");
            std::unique_ptr<sql::PreparedStatement> sqlPreparedStatement(sqlConnection->prepareStatement(ss));
            sqlPreparedStatement->setString(1, i->second.name);
            sqlPreparedStatement->setString(2, i->second.password);
            sqlPreparedStatement->setDouble(3, i->second.trafficConsumed);
            if (i->second.clientTariff == nullptr) {
                sqlPreparedStatement->setInt(4, 0);
                sqlPreparedStatement->setInt(5, 0);
                sqlPreparedStatement->setDouble(6, 0.0);
                sqlPreparedStatement->setDouble(7, 0.0);
                sqlPreparedStatement->setDouble(8, 0.0);
                sqlPreparedStatement->setDouble(9, 0.0);
            }
            else {
                tariffForMonth* tMonth = dynamic_cast<tariffForMonth*>(i->second.clientTariff);
                tariffForTraffic* tTraffic = dynamic_cast<tariffForTraffic*>(i->second.clientTariff);
                if (tMonth) {
                    sqlPreparedStatement->setInt(4, 1);
                    sqlPreparedStatement->setInt(5, (int)tMonth->type);
                    sqlPreparedStatement->setDouble(6, tMonth->costPerMb);
                    sqlPreparedStatement->setDouble(7, tMonth->discount);
                    sqlPreparedStatement->setDouble(8, tMonth->monthlyFee);
                    sqlPreparedStatement->setDouble(9, tMonth->trafficIncluded);
                }
                else if (tTraffic) {
                    sqlPreparedStatement->setInt(4, 2);
                    sqlPreparedStatement->setInt(5, (int)tTraffic->type);
                    sqlPreparedStatement->setDouble(6, tTraffic->costPerMb);
                    sqlPreparedStatement->setDouble(7, tTraffic->discount);
                    sqlPreparedStatement->setDouble(8, 0.0);
                    sqlPreparedStatement->setDouble(9, 0.0);
                }
            }
            sqlPreparedStatement->execute();
        }
        catch (sql::SQLException& ex) {
            std::cerr << " Error " << ex.what() << std::endl;
            std::cerr << " Error code  " << ex.getErrorCode() << std::endl;
        }
    }

}

void TSqlObject::sqlLoad(std::map<std::string, client> &clients, std::string tableName) {

    std::setlocale(LC_NUMERIC, "C");

    try {
        std::unique_ptr<sql::Statement> sqlStatement(sqlConnection->createStatement());
        sql::SQLString ss("select * from " + tableName);
        sqlStatement->execute(ss);

        std::unique_ptr<sql::ResultSet> resultSet(sqlStatement->executeQuery(ss));

        while (resultSet->next()) {
            std::string name, password;
            double trafficConsumed, costPerMb, discount;
            int type;

            name = resultSet->getString("name").c_str();
            password = resultSet->getString("password").c_str();
            trafficConsumed = resultSet->getDouble("tconsumed");
            costPerMb = resultSet->getDouble("costPerMb");
            discount = resultSet->getDouble("discount");
            type = resultSet->getInt("type");

            std::cout << name << std::endl;
            std::cout << password << std::endl;
            std::cout << trafficConsumed << std::endl;
            std::cout << costPerMb << std::endl;
            std::cout << discount << std::endl;
            std::cout << type << std::endl;

            int tarification = resultSet->getInt("tarification");

            tariff* thisTariff = nullptr;

            if (tarification == 1) {
                double monthlyFee, trafficIncluded;
                monthlyFee = resultSet->getDouble("monthlyFee");
                trafficIncluded = resultSet->getDouble("tincluded");
                thisTariff = new tariffForMonth(createTariffType(type), discount, costPerMb, monthlyFee, trafficIncluded);
                client thisClient(name, password, thisTariff, trafficConsumed);
                clients.insert(std::make_pair(name, thisClient));
                continue;
            }
            else if (tarification == 2) {
                thisTariff = new tariffForTraffic(createTariffType(type), discount, costPerMb);
                client thisClient(name, password, thisTariff, trafficConsumed);
                clients.insert(std::make_pair(name, thisClient));
                continue;
            }
            client thisClient(name, password, thisTariff, trafficConsumed);
            clients.insert(std::make_pair(name, thisClient));
        }
    }
    catch (sql::SQLException& ex) {
        std::cerr << " Error " << ex.what() << std::endl;
        std::cerr << " Error code  " << ex.getErrorCode() << std::endl;
    }
}
