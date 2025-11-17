#include "Connection.h"
#include <iostream>
using namespace std;

int Connection::nextId = 1;

Connection::Connection() : id(nextId++), csInId(-1), csOutId(-1), pipeId(-1) {}

Connection::Connection(int id, int csInId, int csOutId, int pipeId)
    : id(id), csInId(csInId), csOutId(csOutId), pipeId(pipeId) {
    updateNextId(id + 1);
}

ostream& operator<<(ostream& out, const Connection& conn) {
    out << "\n=== ÑÎÅÄÈÍÅÍÈÅ ID " << conn.id << " ===" << endl;
    out << "ÊÑ âõîäà: " << conn.csInId << endl;
    out << "ÊÑ âûõîäà: " << conn.csOutId << endl;
    out << "Òðóáà: " << conn.pipeId << endl;
    return out;
}

ofstream& operator<<(ofstream& out, const Connection& conn) {
    out << conn.id << endl
        << conn.csInId << endl
        << conn.csOutId << endl
        << conn.pipeId << endl;
    return out;
}

ifstream& operator>>(ifstream& in, Connection& conn) {
    in >> conn.id;
    in >> conn.csInId;
    in >> conn.csOutId;
    in >> conn.pipeId;
    return in;
}