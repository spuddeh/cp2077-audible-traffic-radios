// ======================================================================================
// Mod Name: Audible Traffic Radios
// Author: Spuddeh
// Description: The settings page, through Mod Settings, and what the plugin is told from it.
// Mod Version: 1.2.0
// Credits: Mod Settings by jackhumbert.
// ======================================================================================

module AudibleTrafficRadios

// Registered by AudibleTrafficRadios.dll.
public native func ATR_SetStation(station: CName, allowed: Bool) -> Void;
public native func ATR_SetOwnCar(plays: Bool) -> Void;
public native func ATR_SetVolume(db: Int32) -> Void;
public native func ATR_SetSpread(db: Int32) -> Void;
public native func ATR_SetRadioChance(percent: Int32) -> Void;
public native func ATR_SetOthersPlay(plays: Bool) -> Void;
public native func ATR_SetThroughFights(plays: Bool) -> Void;

public class ATRSettings extends ScriptableSystem {
  public static func Get() -> ref<ATRSettings> {
    return GameInstance.GetScriptableSystemsContainer(GetGameInstance())
      .Get(n"AudibleTrafficRadios.ATRSettings") as ATRSettings;
  }

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Traffic cars")
  @runtimeProperty("ModSettings.category.order", "1")
  @runtimeProperty("ModSettings.displayName", "Traffic radio volume (dB)")
  @runtimeProperty("ModSettings.description", "Louder or quieter for every traffic radio, and for your own car heard from outside. Each car keeps its own level around it.")
  @runtimeProperty("ModSettings.step", "1")
  @runtimeProperty("ModSettings.min", "-12")
  @runtimeProperty("ModSettings.max", "6")
  public let volume: Int32 = 0;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Traffic cars")
  @runtimeProperty("ModSettings.category.order", "1")
  @runtimeProperty("ModSettings.displayName", "Difference between cars (dB)")
  @runtimeProperty("ModSettings.description", "How far apart the loudest and the quietest car are. Most cars sit near the middle. 0: every car is equally loud.")
  @runtimeProperty("ModSettings.step", "1")
  @runtimeProperty("ModSettings.min", "0")
  @runtimeProperty("ModSettings.max", "12")
  public let spread: Int32 = 9;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Traffic cars")
  @runtimeProperty("ModSettings.category.order", "1")
  @runtimeProperty("ModSettings.displayName", "Cars with their radio on (%)")
  @runtimeProperty("ModSettings.description", "30 is the game's own chance, which differs a little by car. Applies when a car next starts its engine, so mostly to cars that appear after the change.")
  @runtimeProperty("ModSettings.step", "5")
  @runtimeProperty("ModSettings.min", "0")
  @runtimeProperty("ModSettings.max", "100")
  public let radioChance: Int32 = 30;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Traffic cars")
  @runtimeProperty("ModSettings.category.order", "1")
  @runtimeProperty("ModSettings.displayName", "Cars with windows down (%)")
  @runtimeProperty("ModSettings.description", "How many traffic cars drive with a window down. A radio sounds fuller and clearer through it. Applies to cars that appear after the change. 0 leaves every window up, as in the game.")
  @runtimeProperty("ModSettings.step", "5")
  @runtimeProperty("ModSettings.min", "0")
  @runtimeProperty("ModSettings.max", "100")
  public let windowsDown: Int32 = 25;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "When traffic radios play")
  @runtimeProperty("ModSettings.category.order", "3")
  @runtimeProperty("ModSettings.displayName", "While your car radio is on")
  @runtimeProperty("ModSettings.description", "Off: only the station on your own car radio plays, as in the game. World radios and street music go silent too.")
  public let othersPlay: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "When traffic radios play")
  @runtimeProperty("ModSettings.category.order", "3")
  @runtimeProperty("ModSettings.displayName", "In fights and with a wanted level")
  @runtimeProperty("ModSettings.description", "Off: combat and police music silence traffic radios, as in the game. A change applies from the next fight or chase.")
  public let throughFights: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Your car")
  @runtimeProperty("ModSettings.category.order", "4")
  @runtimeProperty("ModSettings.displayName", "Your car's radio is heard from outside")
  @runtimeProperty("ModSettings.description", "Off: your own vehicles play no radio on the street, when you call one or after you get out. The radio inside is not affected.")
  public let ownCar: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationPop")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let bodyHeat: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationHipHop")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let dirge: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationGrowlFm")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let growl: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationEdgerunners")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let hkgn: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationImpulseFM")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let impulse: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationDarkStar")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let darkStar: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationAttRock")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let morroRock: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationElectroIndie")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let nightFM: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationDownTempo")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let pacificDreams: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationLatino")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let principales: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationMetal")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let ritual: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationJazz")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let royalBlue: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationAggroIndie")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let vexelstrom: Bool = true;

  @runtimeProperty("ModSettings.mod", "Audible Traffic Radios")
  @runtimeProperty("ModSettings.category", "Stations traffic cars can play")
  @runtimeProperty("ModSettings.category.order", "2")
  @runtimeProperty("ModSettings.displayName", "Gameplay-Devices-Radio-RadioStationAggroTechno")
  @runtimeProperty("ModSettings.description", "Off: no traffic car picks this station. Cars already playing it keep it until their radio next starts.")
  public let pebkac: Bool = true;

  private func OnAttach() -> Void {
    ModSettings.RegisterListenerToClass(this);
    ModSettings.RegisterListenerToModifications(this);
    this.Apply();
  }

  private func OnDetach() -> Void {
    ModSettings.UnregisterListenerToModifications(this);
    ModSettings.UnregisterListenerToClass(this);
    ATR_ForgetCars();
  }

  public cb func OnModSettingsChange() -> Void {
    this.Apply();
  }

  private func Apply() -> Void {
    ATR_SetVolume(this.volume);
    ATR_SetSpread(this.spread);
    ATR_SetRadioChance(this.radioChance);
    ATR_SetOthersPlay(this.othersPlay);
    ATR_SetThroughFights(this.throughFights);
    ATR_SetOwnCar(this.ownCar);
    ATR_SetStation(n"radio_station_05_pop", this.bodyHeat);
    ATR_SetStation(n"radio_station_04_hiphop", this.dirge);
    ATR_SetStation(n"radio_station_12_growl_fm", this.growl);
    ATR_SetStation(n"radio_station_15_edgerunners", this.hkgn);
    ATR_SetStation(n"radio_station_14_impulse_fm", this.impulse);
    ATR_SetStation(n"radio_station_13_dark_star", this.darkStar);
    ATR_SetStation(n"radio_station_01_att_rock", this.morroRock);
    ATR_SetStation(n"radio_station_03_elec_ind", this.nightFM);
    ATR_SetStation(n"radio_station_09_downtempo", this.pacificDreams);
    ATR_SetStation(n"radio_station_10_latino", this.principales);
    ATR_SetStation(n"radio_station_11_metal", this.ritual);
    ATR_SetStation(n"radio_station_08_jazz", this.royalBlue);
    ATR_SetStation(n"radio_station_02_aggro_ind", this.vexelstrom);
    ATR_SetStation(n"radio_station_07_aggro_techno", this.pebkac);
  }
}
