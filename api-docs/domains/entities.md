# Domain: Entities (`MantleEntityApi`)

Mengelola entitas & mob di dunia: spawn/despawn, pencarian radius & AABB, snapshot posisi/rotasi/velocity, health/damage/efek, AI/target/mount/leash, nametag, tag, equipment, dan NBT entitas.

---

## MantleEntityApi (`ctx->entities`)

Interface manipulasi entitas & mob (`190` fungsi C ABI).

**Total Fungsi C ABI:** `190` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 2867)

### Contoh Penggunaan
```cpp
// Query entitas dalam radius tertentu
auto nearby = server.entities().getInRadius(0, 0.0, 64.0, 0.0, 16.0);
for (const auto& ent : nearby) {
    // ent.runtimeId, ent.typeId, ent.x, ent.y, ent.z
}
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `spawn` | `int64_t` | `const char* dimension, const char* entityTypeId, double x, double y, double z, const char* nameTag` | API-01: spawn() mengembalikan int64_t ActorUniqueID (0 jika gagal) |
| `remove` | `bool` | `const char* entityId` | - |
| `setNameTag` | `bool` | `const char* entityId, const char* nameTag` | - |
| `teleport` | `bool` | `const char* entityId, const char* dimension, double x, double y, double z` | - |
| `queryInRadius` | `bool` | `const char* dimension, double x, double y, double z, double radius, MantleEntitiesQueryCallback cb, void* userData` | - |
| `queryInRadiusSync` | `size_t` | `const char* dimension, double x, double y, double z, double radius, MantleEntitySnapshot* outArray, size_t maxCount` | Sync Query (API-18) |
| `getAttribute` | `bool` | `int64_t uniqueId, const char* attributeName, float* outValue` | Attributes, AI & Physics Control (API-23) |
| `setAttribute` | `bool` | `int64_t uniqueId, const char* attributeName, float value` | - |
| `setAI` | `bool` | `int64_t uniqueId, bool enabled` | - |
| `hasAI` | `bool` | `int64_t uniqueId` | - |
| `setGravity` | `bool` | `int64_t uniqueId, bool enabled` | - |
| `setSilent` | `bool` | `int64_t uniqueId, bool silent` | - |
| `setVelocity` | `bool` | `int64_t uniqueId, float vx, float vy, float vz` | - |
| `getVelocity` | `bool` | `int64_t uniqueId, float* outVx, float* outVy, float* outVz` | - |
| `setFireTicks` | `bool` | `int64_t uniqueId, int32_t ticks` | - |
| `lookAt` | `bool` | `int64_t uniqueId, double x, double y, double z` | - |
| `addPassenger` | `bool` | `int64_t vehicleUniqueId, int64_t passengerUniqueId` | Hierarchy, Scoreboard Tags & Equipment (API-31) |
| `ejectPassengers` | `bool` | `int64_t vehicleUniqueId` | - |
| `addScoreboardTag` | `bool` | `int64_t uniqueId, const char* tag` | - |
| `removeScoreboardTag` | `bool` | `int64_t uniqueId, const char* tag` | - |
| `hasScoreboardTag` | `bool` | `int64_t uniqueId, const char* tag` | - |
| `setEntityEquipment` | `bool` | `int64_t uniqueId, MantleEquipmentSlot slot, const MantleItemStack* item` | - |
| `damageEntity` | `bool` | `int64_t uniqueId, float amount, const char* cause, int64_t attackerUniqueId` | Batch 2: Bridge @minecraft/server P0 Entity APIs (API-U29..U32, U34, U113, U114) |
| `triggerEntityEvent` | `bool` | `int64_t uniqueId, const char* eventName` | - |
| `playAnimation` | `bool` | `int64_t uniqueId, const char* animation, const char* controller, float blendOutTime` | - |
| `addEntityEffect` | `bool` | `int64_t uniqueId, const char* effectId, int32_t durationSec, int32_t amplifier, bool showParticles` | - |
| `removeEntityEffect` | `bool` | `int64_t uniqueId, const char* effectId` | - |
| `clearEntityEffects` | `bool` | `int64_t uniqueId` | - |
| `hasEntityEffect` | `bool` | `int64_t uniqueId, const char* effectId` | - |
| `getEntityEffects` | `size_t` | `int64_t uniqueId, MantleEffectInfo* outArray, size_t maxCount` | - |
| `getEntityEquipment` | `bool` | `int64_t uniqueId, MantleEquipmentSlot slot, MantleSlotItem* outSlotItem` | - |
| `setEntityRotation` | `bool` | `int64_t uniqueId, float yaw, float pitch` | - |
| `getEntityRotation` | `bool` | `int64_t uniqueId, float* outYaw, float* outPitch` | - |
| `getEntityState` | `bool` | `int64_t uniqueId, MantleEntitySnapshot* outSnapshot` | Batch 3A: Entity State, Vitals, Persistence, Invulnerable, Visibility & FloatingText (API-U28, U33, U35, U196) |
| `isEntityValid` | `bool` | `int64_t uniqueId` | - |
| `setEntityHealth` | `bool` | `int64_t uniqueId, float health` | - |
| `setEntityMaxHealth` | `bool` | `int64_t uniqueId, float maxHealth` | - |
| `setPersistent` | `bool` | `int64_t uniqueId, bool persistent` | - |
| `setInvulnerable` | `bool` | `int64_t uniqueId, bool invulnerable` | - |
| `setInvisible` | `bool` | `int64_t uniqueId, bool invisible` | - |
| `isInvisible` | `bool` | `int64_t uniqueId` | - |
| `setCustomNameVisible` | `bool` | `int64_t uniqueId, bool visible` | - |
| `spawnFloatingText` | `int64_t` | `const char* viewerOrNull, const char* dimension, double x, double y, double z, const char* text` | - |
| `updateFloatingText` | `bool` | `int64_t holoId, const char* text` | - |
| `removeFloatingText` | `bool` | `int64_t holoId` | - |
| `getEntityNbt` | `size_t` | `int64_t uniqueId, char* outBuf, size_t bufSize` | Batch 3B: Entity NBT & Mob Target Control (API-U149, API-U150) |
| `setEntityNbt` | `bool` | `int64_t uniqueId, const char* nbtBase64` | - |
| `getMobTarget` | `int64_t` | `int64_t mobUniqueId` | - |
| `setMobTarget` | `bool` | `int64_t mobUniqueId, int64_t targetUniqueId` | - |
| `setCollidable` | `bool` | `int64_t uniqueId, bool collidable` | P1 Batch 3: Entity Collidable Toggle & Cached Spawn Reason (API-U42, API-U366) |
| `getEntitySpawnReason` | `MantleSpawnReason` | `int64_t uniqueId` | - |
| `moveEntityTo` | `bool` | `int64_t mobId, double x, double y, double z, float speed` | P1 Native Batch 4: All 13 Remaining MantleEntityApi Native Controls (100% Entity P1 Done!) (API-U151, U152, U154, U177, U197, U198, U222, U223, U240, U267, U385, U387, U459) |
| `hasLineOfSight` | `bool` | `int64_t entityId, int64_t targetId` | - |
| `setItemPickupDelay` | `bool` | `int64_t itemEntityId, int32_t ticks` | - |
| `setItemOwner` | `bool` | `int64_t itemEntityId, const char* xuid` | - |
| `setVillagerProfession` | `bool` | `int64_t entityId, int32_t profession` | - |
| `setVillagerLevel` | `bool` | `int64_t entityId, int32_t level` | - |
| `setVillagerExperience` | `bool` | `int64_t entityId, int32_t xp` | - |
| `setVillagerBiomeType` | `bool` | `int64_t entityId, int32_t biomeType` | - |
| `isSilent` | `bool` | `int64_t uniqueId` | - |
| `getEntityMaxHealth` | `float` | `int64_t uniqueId` | - |
| `getEntityAge` | `int32_t` | `int64_t uniqueId` | - |
| `setEntityAge` | `bool` | `int64_t uniqueId, int32_t ageTicks` | - |
| `getNearbyEntitiesBox` | `size_t` | `int64_t entityId, double rx, double ry, double rz, MantleEntitySnapshot* outArray, size_t maxCount` | - |
| `ejectVehicle` | `bool` | `int64_t passengerUniqueId` | - |
| `isEntityDead` | `bool` | `int64_t uniqueId` | - |
| `isEntityOnGround` | `bool` | `int64_t uniqueId` | - |
| `setArmorStandFlags` | `bool` | `int64_t entityId, bool isSmall, bool showArms, bool isMarker, bool noBasePlate` | - |
| `getEntityGravity` | `bool` | `int64_t uniqueId` | - |
| `isEntitySwimming` | `bool` | `int64_t uniqueId` | - |
| `isEntityGliding` | `bool` | `int64_t uniqueId` | - |
| `isEntityInLava` | `bool` | `int64_t uniqueId` | - |
| `setSitting` | `bool` | `int64_t entityId, bool sitting` | - |
| `setTamed` | `bool` | `int64_t entityId, bool tamed` | - |
| `setSaddled` | `bool` | `int64_t entityId, bool saddled` | - |
| `getEntityEquipmentAll` | `size_t` | `int64_t uniqueId, MantleSlotItem* out6` | - |
| `setEntityEquipmentAll` | `bool` | `int64_t uniqueId, const MantleItemStack* items6` | - |
| `setMobFollowRange` | `bool` | `int64_t uniqueId, float range` | - |
| `setEntityAttackDamage` | `bool` | `int64_t uniqueId, float damage` | - |
| `setEntityArmor` | `bool` | `int64_t uniqueId, float armor` | - |
| `setEntityKnockbackRes` | `bool` | `int64_t uniqueId, float resistance` | - |
| `setArmorStandLockedSlots` | `bool` | `int64_t entityId, uint32_t slotMask` | - |
| `setEntityScale` | `bool` | `int64_t uniqueId, float scale` | P1 Final Batch (Hybrid U41, U307, U360 + Bridge U36, U37, U38, U39, U40, U115, U137) |
| `setBaby` | `bool` | `int64_t uniqueId, bool baby` | - |
| `extinguishFire` | `bool` | `int64_t uniqueId` | - |
| `getLastDamageCause` | `size_t` | `int64_t uniqueId, char* outBuf, size_t bufSize` | - |
| `spawnEntityWithEquipment` | `int64_t` | `const char* dimension, const char* typeId, double x, double y, double z, const char* nameTag, const MantleItemStack* equipment6` | - |
| `getEntityTypeCategory` | `size_t` | `const char* typeId, char* outBuf, size_t bufSize` | - |
| `isEntityAlive` | `bool` | `int64_t uniqueId` | - |
| `launchProjectile` | `int64_t` | `int64_t shooterId, const char* projectileTypeId, float vx, float vy, float vz` | - |
| `getOwner` | `int64_t` | `int64_t uniqueId` | - |
| `setOwner` | `bool` | `int64_t uniqueId, int64_t ownerId` | - |
| `setLeashHolder` | `bool` | `int64_t uniqueId, int64_t holderId` | - |
| `getPassengers` | `size_t` | `int64_t uniqueId, int64_t* outIds, size_t maxCount` | - |
| `getVehicle` | `int64_t` | `int64_t uniqueId` | - |
| `setEntityVariant` | `bool` | `int64_t uniqueId, int32_t variant` | - |
| `setEntityColor` | `bool` | `int64_t uniqueId, int32_t color` | - |
| `setArmorStandPoseIndex` | `bool` | `int64_t uniqueId, int32_t poseIndex` | - |
| `getItemEntityStack` | `bool` | `int64_t itemEntityId, MantleSlotItem* outSlotItem` | - |
| `getEntityBoundingBox` | `bool` | `int64_t uniqueId, MantleAABB* outBox` | - |
| `getEntityHeadLocation` | `bool` | `int64_t uniqueId, double* outX, double* outY, double* outZ` | - |
| `getViewDirection` | `bool` | `int64_t uniqueId, float* outDx, float* outDy, float* outDz` | - |
| `applyImpulse` | `bool` | `int64_t uniqueId, float vx, float vy, float vz` | - |
| `clearVelocity` | `bool` | `int64_t uniqueId` | - |
| `isEntityInWater` | `bool` | `int64_t uniqueId` | - |
| `setFuseTicks` | `bool` | `int64_t tntId, int32_t ticks` | Extended Entity & Mob State Controls |
| `setCreeperPowered` | `bool` | `int64_t creeperId, bool powered` | - |
| `getEntityHomePos` | `bool` | `int64_t uniqueId, int32_t* outX, int32_t* outY, int32_t* outZ` | - |
| `setEntityHomePos` | `bool` | `int64_t uniqueId, int32_t x, int32_t y, int32_t z` | - |
| `getVillagerJobSite` | `bool` | `int64_t villagerId, int32_t* outX, int32_t* outY, int32_t* outZ` | - |
| `setProjectileDamage` | `bool` | `int64_t projectileId, float damage` | - |
| `setArrowPierceLevel` | `bool` | `int64_t arrowId, int32_t level` | - |
| `setProjectileCritical` | `bool` | `int64_t projectileId, bool critical` | - |
| `setCreeperIgnited` | `bool` | `int64_t creeperId, bool ignited` | - |
| `explodeCreeperNow` | `bool` | `int64_t creeperId` | - |
| `setEndermanCarriedBlock` | `bool` | `int64_t endermanId, const char* blockId` | - |
| `setWolfCollarColor` | `bool` | `int64_t wolfId, int32_t color` | - |
| `setWolfAngry` | `bool` | `int64_t wolfId, bool angry` | - |
| `setShulkerPeek` | `bool` | `int64_t shulkerId, float peek` | - |
| `setBeeAnger` | `bool` | `int64_t beeId, int32_t ticks` | - |
| `isInsideVehicle` | `bool` | `int64_t uniqueId` | - |
| `isVehicleEmpty` | `bool` | `int64_t vehicleId` | - |
| `setIronGolemPlayerCreated` | `bool` | `int64_t golemId, bool playerCreated` | - |
| `setSlimeSize` | `bool` | `int64_t entityId, int32_t size` | - |
| `setPhantomSize` | `bool` | `int64_t entityId, int32_t size` | - |
| `setWardenAnger` | `bool` | `int64_t wardenId, int64_t targetId, int32_t anger` | - |
| `setPiglinZombificationImmune` | `bool` | `int64_t entityId, bool immune` | - |
| `setGuardianElder` | `bool` | `int64_t entityId, bool elder` | - |
| `setSheared` | `bool` | `int64_t entityId, bool sheared` | - |
| `setEntityNoClip` | `bool` | `int64_t entityId, bool noClip` | - |
| `getEntityCategory` | `size_t` | `int64_t uniqueId, char* outBuf, size_t bufSize` | - |
| `setCustomProjectileVelocity` | `bool` | `int64_t projectileId, float vx, float vy, float vz` | - |
| `getProjectileShooter` | `int64_t` | `int64_t projectileId` | - |
| `isProjectileInGround` | `bool` | `int64_t projectileId` | - |
| `getPaintingMotif` | `size_t` | `int64_t entityId, char* outBuf, size_t bufSize` | - |
| `setPaintingMotif` | `bool` | `int64_t entityId, const char* motifName` | - |
| `setMinecartMaxSpeed` | `bool` | `int64_t minecartId, float maxSpeed` | - |
| `setMinecartDisplayBlock` | `bool` | `int64_t minecartId, const char* blockId` | - |
| `setArrowPickupStatus` | `bool` | `int64_t arrowId, int32_t status` | - |
| `restockVillagerTrades` | `bool` | `int64_t villagerId` | - |
| `setEndermanScreaming` | `bool` | `int64_t entityId, bool screaming` | - |
| `setShulkerColor` | `bool` | `int64_t shulkerId, int32_t color` | - |
| `setTropicalFishVariant` | `bool` | `int64_t fishId, int32_t variant` | - |
| `setHorseStyle` | `bool` | `int64_t horseId, int32_t style` | - |
| `getEntityTicksLived` | `int32_t` | `int64_t uniqueId` | - |
| `setEntityTicksLived` | `bool` | `int64_t uniqueId, int32_t ticks` | - |
| `isEntityPersistent` | `bool` | `int64_t uniqueId` | - |
| `setMobAware` | `bool` | `int64_t uniqueId, bool aware` | - |
| `setAllayDancing` | `bool` | `int64_t allayId, bool dancing` | - |
| `setSnifferState` | `bool` | `int64_t snifferId, int32_t state` | - |
| `setArmadilloState` | `bool` | `int64_t armadilloId, int32_t state` | - |
| `setCamelDashing` | `bool` | `int64_t camelId, bool dashing` | - |
| `getEntityAirSupply` | `int32_t` | `int64_t uniqueId` | - |
| `setEntityMaxAirSupply` | `bool` | `int64_t uniqueId, int32_t maxTicks` | - |
| `setGuardianLaserTarget` | `bool` | `int64_t guardianId, int64_t targetId` | - |
| `setVexLifeTicks` | `bool` | `int64_t vexId, int32_t ticks` | - |
| `setGoatScreaming` | `bool` | `int64_t goatId, bool screaming` | - |
| `setGoatHorns` | `bool` | `int64_t goatId, bool leftHorn, bool rightHorn` | - |
| `setBeeNectar` | `bool` | `int64_t beeId, bool hasNectar` | - |
| `setBeeStung` | `bool` | `int64_t beeId, bool hasStung` | - |
| `setEntityFireImmune` | `bool` | `int64_t uniqueId, bool immune` | - |
| `isEntityFireImmune` | `bool` | `int64_t uniqueId` | - |
| `setEndCrystalShowBase` | `bool` | `int64_t crystalId, bool showBase` | - |
| `setEndCrystalBeamTarget` | `bool` | `int64_t crystalId, int32_t x, int32_t y, int32_t z` | - |
| `setFallingBlockDropItem` | `bool` | `int64_t fallingId, bool dropItem` | - |
| `getEntityVariant` | `int32_t` | `int64_t uniqueId` | - |
| `getEntityColor` | `int32_t` | `int64_t uniqueId` | - |
| `addEntityVelocity` | `bool` | `int64_t uniqueId, float dvx, float dvy, float dvz` | - |
| `detonateFirework` | `bool` | `int64_t fireworkId` | - |
| `setFireworkShotAtAngle` | `bool` | `int64_t fireworkId, bool shotAtAngle` | - |
| `setArrowKnockbackStrength` | `bool` | `int64_t arrowId, int32_t level` | - |
| `setWitherInvulTicks` | `bool` | `int64_t witherId, int32_t ticks` | - |
| `getEntityPassengersRecursive` | `size_t` | `int64_t uniqueId, int64_t* outIds, size_t maxCount` | - |
| `getEntityFacing` | `size_t` | `int64_t uniqueId, char* outBuf, size_t bufSize` | - |
| `teleportWithVelocity` | `bool` | `int64_t uniqueId, const char* dimension, double x, double y, double z, float vx, float vy, float vz` | - |
| `setMobTargetPlayer` | `bool` | `int64_t mobId, const char* playerName` | - |
| `setThrownPotionEffect` | `bool` | `int64_t potionId, const char* effectId, int32_t durationTicks, int32_t amplifier` | - |
| `setZombieVillagerConversionTime` | `bool` | `int64_t entityId, int32_t ticks` | - |
| `setCreeperExplosionRadius` | `bool` | `int64_t creeperId, float radius` | - |
| `setEntityHitboxSize` | `bool` | `int64_t entityId, float width, float height` | - |
| `getEntityHitboxSize` | `bool` | `int64_t entityId, float* outWidth, float* outHeight` | - |
| `isEntityLookingAt` | `bool` | `int64_t entityId, double x, double y, double z, float maxAngleDeg` | - |
| `getEntityDistanceSq` | `double` | `int64_t entityIdA, int64_t entityIdB` | - |
| `setVillagerWillingToBreed` | `bool` | `int64_t villagerId, bool willing` | - |
| `setTntSourceEntity` | `bool` | `int64_t tntId, int64_t sourceEntityId` | - |
| `setEndermanTeleportDisabled` | `bool` | `int64_t endermanId, bool disabled` | - |
| `getAttributeBase` | `float` | `int64_t uniqueId, const char* attrName` | - |
| `resetAttribute` | `bool` | `int64_t uniqueId, const char* attrName` | - |
| `getEntitySpeed` | `double` | `int64_t uniqueId` | - |
| `isEntityMoving` | `bool` | `int64_t uniqueId` | - |
| `getScoreboardTags` | `size_t` | `int64_t uniqueId, MantleStringVisitorCallback cb, void* userData` | Mengiterasi seluruh scoreboard tag pada entity (pasangan `addScoreboardTag`/`removeScoreboardTag`). |

---

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::EntityManager`

**Public Methods (53):**
```cpp
explicit EntityManager(const MantleEntityApi* api = nullptr) : api_(api);
int64_t spawn(const std::string& dimension, const std::string& entityTypeId, double x, double y, double z, const std::string& nameTag = "") const;
bool remove(int64_t uniqueId) const;
bool remove(const std::string& entityId) const;
bool setNameTag(int64_t uniqueId, const std::string& nameTag) const;
bool setNameTag(const std::string& entityId, const std::string& nameTag) const;
bool teleport(int64_t uniqueId, const std::string& dimension, double x, double y, double z) const;
bool teleport(const std::string& entityId, const std::string& dimension, double x, double y, double z) const;
std::vector<MantleEntitySnapshot> queryInRadius(const std::string& dimension, double x, double y, double z, double radius, size_t maxCount = 128) const;
bool queryInRadiusAsync(const std::string& dimension, double x, double y, double z, double radius, std::function<void(const std::string& entitiesJson)> cb) const;
std::function<void(const std::string& entitiesJson)> cb) const;
std::optional<MantleEntitySnapshot> getState(int64_t uniqueId) const;
bool isValid(int64_t uniqueId) const;
bool isAlive(int64_t uniqueId) const;
std::optional<float> getAttribute(int64_t uniqueId, const std::string& attributeName) const;
bool setAttribute(int64_t uniqueId, const std::string& attributeName, float value) const;
bool setHealth(int64_t uniqueId, float health) const;
bool setMaxHealth(int64_t uniqueId, float maxHealth) const;
bool damage(int64_t uniqueId, float amount, const std::string& cause = "entity_attack", int64_t attackerUniqueId = 0) const;
bool setAI(int64_t uniqueId, bool enabled) const;
bool hasAI(int64_t uniqueId) const;
bool setGravity(int64_t uniqueId, bool enabled) const;
bool setSilent(int64_t uniqueId, bool silent) const;
bool setVelocity(int64_t uniqueId, float vx, float vy, float vz) const;
std::optional<Vec3f> getVelocity(int64_t uniqueId) const;
bool applyImpulse(int64_t uniqueId, float vx, float vy, float vz) const;
bool lookAt(int64_t uniqueId, double x, double y, double z) const;
bool setPersistent(int64_t uniqueId, bool persistent) const;
bool setInvulnerable(int64_t uniqueId, bool invulnerable) const;
bool setInvisible(int64_t uniqueId, bool invisible) const;
bool setScale(int64_t uniqueId, float scale) const;
bool addEffect(int64_t uniqueId, const std::string& effectId, int32_t durationSec, int32_t amplifier = 0, bool showParticles = true) const;
bool removeEffect(int64_t uniqueId, const std::string& effectId) const;
bool clearEffects(int64_t uniqueId) const;
std::vector<MantleEffectInfo> getEffects(int64_t uniqueId, size_t maxCount = 32) const;
bool setEquipment(int64_t uniqueId, MantleEquipmentSlot slot, const MantleItemStack* item) const;
bool setEquipment(int64_t uniqueId, MantleEquipmentSlot slot, const ItemStackBuilder& builder) const;
std::optional<MantleSlotItem> getEquipment(int64_t uniqueId, MantleEquipmentSlot slot) const;
bool addTag(int64_t uniqueId, const std::string& tag) const;
bool removeTag(int64_t uniqueId, const std::string& tag) const;
bool hasTag(int64_t uniqueId, const std::string& tag) const;
std::vector<int64_t> getPassengers(int64_t uniqueId, size_t maxCount = 16) const;
bool triggerEvent(int64_t uniqueId, const std::string& eventName) const;
bool playAnimation(int64_t uniqueId, const std::string& animation, const std::string& controller = "", float blendOutTime = 0.0f) const;
int64_t launchProjectile(int64_t shooterId, const std::string& projectileTypeId, float vx, float vy, float vz) const;
std::optional<std::string> getNbt(int64_t uniqueId) const;
bool setNbt(int64_t uniqueId, const std::string& nbtBase64) const;
int64_t spawnFloatingText(const std::string& dimension, double x, double y, double z, const std::string& text, const std::string& viewerOrEmpty = "") const;
bool updateFloatingText(int64_t holoId, const std::string& text) const;
bool removeFloatingText(int64_t holoId) const;
const MantleEntityApi* raw() const;
const MantleEntityApi* operator->() const;
explicit operator bool() const;
```

### `struct mantle::sdk::Vec3d`

**Public Fields:**
```cpp
double x = 0.0;
double y = 0.0;
double z = 0.0;
```

### `struct mantle::sdk::Vec3f`

**Public Fields:**
```cpp
float x = 0.0f;
float y = 0.0f;
float z = 0.0f;
```

---

[← Kembali ke Indeks](../README.md)


---

## Per-Viewer Floating Text / Hologram Controls (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `moveFloatingText` | `bool moveFloatingText(int64_t holoId, const char* dimension, double x, double y, double z)` | Memindahkan posisi hologram ke dimensi/koordinat baru. |
| `showFloatingTextTo` | `bool showFloatingTextTo(int64_t holoId, const char* viewerPlayer)` | Menampilkan kembali hologram ke viewer tertentu. |
| `hideFloatingTextFrom` | `bool hideFloatingTextFrom(int64_t holoId, const char* viewerPlayer)` | Menyembunyikan hologram dari viewer tertentu tanpa menghapus hologram global. |
| `updateFloatingTextFor` | `bool updateFloatingTextFor(int64_t holoId, const char* viewerPlayer, const char* text)` | Menetapkan teks hologram khusus untuk satu viewer (mendukung placeholder per-player). |


---

## Wave 2 Fase W2-1: Floating Text Lifecycle & Cleanup (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `getFloatingTextInfo` | `bool getFloatingTextInfo(int64_t holoId, MantleFloatingTextInfo* outInfo)` | Membaca informasi hologram aktif (`dimension`, posisi, `text`, `ownerPlugin`, `visible`). |
| `listFloatingTexts` | `size_t listFloatingTexts(int64_t* outIds, size_t maxCount)` | Mengambil daftar seluruh ID hologram aktif (two-pass). |
| `clearPluginFloatingTexts` | `size_t clearPluginFloatingTexts(const char* pluginName)` | Hot-reload cleanup seluruh hologram milik plugin tertentu. |
| `setFloatingTextScale` | `bool setFloatingTextScale(int64_t holoId, float scale)` | Mengatur skala tampilan hologram secara live (`SetActorDataPacket` key `38`). |
| `setFloatingTextClickable` | `bool setFloatingTextClickable(int64_t holoId, float hitboxWidth, float hitboxHeight)` | Mengatur ukuran hitbox klik hologram (`SetActorDataPacket` keys `53`/`54`, terhubung ke `onFakeEntityInteract`). |
