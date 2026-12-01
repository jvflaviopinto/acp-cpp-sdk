#include <acp/qt/agent_client.hpp>
#include <acp/qt/session_model.hpp>

#include <QCoreApplication>

int main(int argc, char** argv) {
    QCoreApplication app{argc, argv};
    acp::qt::SessionModel model;
    return model.rowCount() == 0 ? 0 : 1;
}
