// ======================================================================================
// Mod Name: Audible Traffic Radios
// Author: Spuddeh
// Description: Windows down on some traffic cars, and which cars keep their radio.
// Mod Version: 1.2.0
// ======================================================================================

module AudibleTrafficRadios

// Registered by AudibleTrafficRadios.dll.
public native func ATR_KeepRadio(car: EntityID) -> Void;
public native func ATR_ForgetCars() -> Void;

// The vehicle sets up its windows once, as it appears. One marked open before that starts with the glass already down.
// The share is taken from the entity id, so a car keeps its windows while it exists. Ids come in runs, so the id is
// scattered first: taken as it is, one run could have every window down.
//
// A traffic car is named to the plugin here, as it appears: the game drops its crowd flag when it leaves its lane.
@wrapMethod(VehicleComponent)
private final func EvaluateWindowState() -> Void {
  let car: wref<VehicleObject> = this.GetVehicle();
  let settings: ref<ATRSettings> = ATRSettings.Get();
  if car.IsCrowdVehicle() {
    ATR_KeepRadio(car.GetEntityID());
  };
  if IsDefined(settings) && IsDefined(car as CarObject) && car.IsCrowdVehicle() && !car.IsPrevention() {
    let roll: Uint32 = ((EntityID.GetHash(car.GetEntityID()) % 10007u) * 6187u) % 10007u;
    if Cast<Int32>((roll * 100u) / 10007u) < settings.windowsDown {
      this.GetPS().SetWindowState(EVehicleDoor.seat_front_left, EVehicleWindowState.Open);
      if ((roll * 3571u) % 10007u) % 5u < 2u {
        this.GetPS().SetWindowState(EVehicleDoor.seat_front_right, EVehicleWindowState.Open);
      };
    };
  };
  wrappedMethod();
}

// A car V has driven keeps its radio once V is out, whoever it belonged to.
@wrapMethod(VehicleComponent)
protected cb func OnMountingEvent(evt: ref<MountingEvent>) -> Bool {
  let rider: ref<GameObject> = GameInstance.FindEntityByID(this.GetVehicle().GetGame(), evt.request.lowLevelMountingInfo.childId) as GameObject;
  if IsDefined(rider) && rider.IsPlayer() && VehicleComponent.IsDriverSlot(evt.request.lowLevelMountingInfo.slotId.id) {
    ATR_KeepRadio(this.GetVehicle().GetEntityID());
  };
  return wrappedMethod(evt);
}
