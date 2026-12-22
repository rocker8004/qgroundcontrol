#include "PerimeterScanPlanCreator.h"

#include "MissionController.h"
#include "PerimeterScanComplexItem.h"
#include "PlanMasterController.h"
#include "QGCMAVLink.h"
#include "Vehicle.h"

PerimeterScanPlanCreator::PerimeterScanPlanCreator(PlanMasterController* planMasterController)
    : PlanCreator(planMasterController, PerimeterScanComplexItem::tr(PerimeterScanComplexItem::canonicalName), QStringLiteral("/qmlimages/PlanCreator/SurveyPlanCreator.png"),
                  QGCMAVLink::allVehicleClasses())
{}

void PerimeterScanPlanCreator::createPlan(const QGeoCoordinate& mapCenterCoord)
{
    _planMasterController->removeAll();
    if (_planMasterController->controllerVehicle()->vehicleClass() == QGCMAVLink::VehicleClassRoverBoat) {
        _missionController->insertComplexMissionItem(PerimeterScanComplexItem::canonicalName, mapCenterCoord, -1, true);
        return;
    }
    VisualMissionItem* takeoffItem = _missionController->insertTakeoffItem(mapCenterCoord, -1);
    _missionController->insertComplexMissionItem(PerimeterScanComplexItem::canonicalName, mapCenterCoord, -1);
    _missionController->insertLandItem(mapCenterCoord, -1);
    _missionController->setCurrentPlanViewSeqNum(takeoffItem->sequenceNumber(), true);
}
