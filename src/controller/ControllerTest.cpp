#include <QTest>
#include "Controller.h"

class ControllerTest : public QObject
{
    Q_OBJECT

private slots:
    void testSignalSlot()
    {
        Controller controller;
        QSignalSpy spyData(&controller, &Controller::requestData);
        QSignalSpy spyError(&controller, &Controller::errorOccurred);

        controller.onUserAction();
        QCOMPARE(spyData.count(), 1);
        QCOMPARE(spyError.count(), 0);
    }
};

QTEST_MAIN(ControllerTest)
#include "ControllerTest.moc"
