#include "messagecontroller.h"
#include "messagemapper.h"


MessageMapper::MessageMapper(sqlite::Database connection) :
    m_messageConnection(connection){

}