/**
 * Lightweight zero-scan registry of all active CarScript vehicles.
 * Registers on EEInit and unregisters on EEDelete with O(1) overhead.
 */
class AegisVehicleRegistry
{
	protected static ref array<CarScript> s_Vehicles;

	static array<CarScript> GetAll()
	{
		if (!s_Vehicles)
			s_Vehicles = new array<CarScript>();
		return s_Vehicles;
	}

	static void Register(CarScript v)
	{
		if (!v)
			return;
		array<CarScript> all = GetAll();
		if (all.Find(v) == -1)
			all.Insert(v);
	}

	static void Unregister(CarScript v)
	{
		if (!v || !s_Vehicles)
			return;
		int idx = s_Vehicles.Find(v);
		if (idx != -1)
			s_Vehicles.Remove(idx);
	}
}

modded class CarScript
{
	override void EEInit()
	{
		super.EEInit();
		if (GetGame() && GetGame().IsServer())
			AegisVehicleRegistry.Register(this);
	}

	override void EEDelete(EntityAI parent)
	{
		if (GetGame() && GetGame().IsServer())
			AegisVehicleRegistry.Unregister(this);
		super.EEDelete(parent);
	}
}
