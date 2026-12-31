#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend hybrid (native + bridge)
typedef struct MantleEntityApi {
    uint32_t structSize;
    // API-01: spawn() mengembalikan int64_t ActorUniqueID (0 jika gagal)
    int64_t (*spawn)(const char* dimension, const char* entityTypeId,
                     double x, double y, double z, const char* nameTag);
    bool (*remove)(const char* entityId);
    bool (*setNameTag)(const char* entityId, const char* nameTag);
    bool (*teleport)(const char* entityId, const char* dimension, double x, double y, double z);
    bool (*queryInRadius)(const char* dimension, double x, double y, double z,
                          double radius, MantleEntitiesQueryCallback cb, void* userData,
                          MantleDestroyUserDataFn destroyUserData);

    // Sync Query (API-18)
    size_t (*queryInRadiusSync)(const char* dimension, double x, double y, double z,
                                double radius, MantleEntitySnapshot* outArray, size_t maxCount);

    // Attributes, AI & Physics Control (API-23)
    bool (*getAttribute)(int64_t uniqueId, const char* attributeName, float* outValue);
    bool (*setAttribute)(int64_t uniqueId, const char* attributeName, float value);
    bool (*setAI)(int64_t uniqueId, bool enabled);
    bool (*hasAI)(int64_t uniqueId);
    bool (*setGravity)(int64_t uniqueId, bool enabled);
    bool (*setSilent)(int64_t uniqueId, bool silent);
    bool (*setVelocity)(int64_t uniqueId, float vx, float vy, float vz);
    bool (*getVelocity)(int64_t uniqueId, float* outVx, float* outVy, float* outVz);
    bool (*setFireTicks)(int64_t uniqueId, int32_t ticks);
    bool (*lookAt)(int64_t uniqueId, double x, double y, double z);

    // Hierarchy, Scoreboard Tags & Equipment (API-31)
    bool (*addPassenger)(int64_t vehicleUniqueId, int64_t passengerUniqueId);
    bool (*ejectPassengers)(int64_t vehicleUniqueId);
    bool (*addScoreboardTag)(int64_t uniqueId, const char* tag);
    bool (*removeScoreboardTag)(int64_t uniqueId, const char* tag);
    bool (*hasScoreboardTag)(int64_t uniqueId, const char* tag);
    bool (*setEntityEquipment)(int64_t uniqueId, MantleEquipmentSlot slot, const MantleItemStack* item);

    // Bridge @minecraft/server Entity APIs
    bool (*damageEntity)(int64_t uniqueId, float amount, const char* cause, int64_t attackerUniqueId);
    bool (*triggerEntityEvent)(int64_t uniqueId, const char* eventName);
    bool (*playAnimation)(int64_t uniqueId, const char* animation, const char* controller, float blendOutTime);
    bool (*addEntityEffect)(int64_t uniqueId, const char* effectId, int32_t durationSec,
                            int32_t amplifier, bool showParticles);
    bool (*removeEntityEffect)(int64_t uniqueId, const char* effectId);
    bool (*clearEntityEffects)(int64_t uniqueId);
    bool (*hasEntityEffect)(int64_t uniqueId, const char* effectId);
    size_t (*getEntityEffects)(int64_t uniqueId, MantleEffectInfo* outArray, size_t maxCount);
    bool (*getEntityEquipment)(int64_t uniqueId, MantleEquipmentSlot slot, MantleSlotItem* outSlotItem);
    bool (*setEntityRotation)(int64_t uniqueId, float yaw, float pitch);
    bool (*getEntityRotation)(int64_t uniqueId, float* outYaw, float* outPitch);

    // Entity State, Vitals, Persistence, Invulnerable, Visibility & FloatingText
    bool (*getEntityState)(int64_t uniqueId, MantleEntitySnapshot* outSnapshot);
    bool (*isEntityValid)(int64_t uniqueId);
    bool (*setEntityHealth)(int64_t uniqueId, float health);
    bool (*setEntityMaxHealth)(int64_t uniqueId, float maxHealth);
    bool (*setPersistent)(int64_t uniqueId, bool persistent);
    bool (*setInvulnerable)(int64_t uniqueId, bool invulnerable);
    bool (*setInvisible)(int64_t uniqueId, bool invisible);
    bool (*isInvisible)(int64_t uniqueId);
    bool (*setCustomNameVisible)(int64_t uniqueId, bool visible);
    int64_t (*spawnFloatingText)(const char* viewerOrNull, const char* dimension,
                                 double x, double y, double z, const char* text);
    bool (*updateFloatingText)(int64_t holoId, const char* text);
    bool (*removeFloatingText)(int64_t holoId);

    // Entity NBT & Mob Target Control
    size_t (*getEntityNbt)(int64_t uniqueId, char* outBuf, size_t bufSize);
    bool (*setEntityNbt)(int64_t uniqueId, const char* nbtBase64);
    int64_t (*getMobTarget)(int64_t mobUniqueId);
    bool (*setMobTarget)(int64_t mobUniqueId, int64_t targetUniqueId);

    // Entity Collidable Toggle & Cached Spawn Reason
    bool (*setCollidable)(int64_t uniqueId, bool collidable);
    MantleSpawnReason (*getEntitySpawnReason)(int64_t uniqueId);

    // Native Entity Controls
    bool (*moveEntityTo)(int64_t mobId, double x, double y, double z, float speed);
    bool (*hasLineOfSight)(int64_t entityId, int64_t targetId);
    bool (*setItemPickupDelay)(int64_t itemEntityId, int32_t ticks);
    bool (*setItemOwner)(int64_t itemEntityId, const char* xuid);
    bool (*setVillagerProfession)(int64_t entityId, int32_t profession);
    bool (*setVillagerLevel)(int64_t entityId, int32_t level);
    bool (*setVillagerExperience)(int64_t entityId, int32_t xp);
    bool (*setVillagerBiomeType)(int64_t entityId, int32_t biomeType);
    bool (*isSilent)(int64_t uniqueId);
    float (*getEntityMaxHealth)(int64_t uniqueId);
    int32_t (*getEntityAge)(int64_t uniqueId);
    bool (*setEntityAge)(int64_t uniqueId, int32_t ageTicks);
    size_t (*getNearbyEntitiesBox)(int64_t entityId, double rx, double ry, double rz,
                                   MantleEntitySnapshot* outArray, size_t maxCount);
    bool (*ejectVehicle)(int64_t passengerUniqueId);
    bool (*isEntityDead)(int64_t uniqueId);
    bool (*isEntityOnGround)(int64_t uniqueId);
    bool (*setArmorStandFlags)(int64_t entityId, bool isSmall, bool showArms, bool isMarker, bool noBasePlate);
    bool (*getEntityGravity)(int64_t uniqueId);
    bool (*isEntitySwimming)(int64_t uniqueId);
    bool (*isEntityGliding)(int64_t uniqueId);
    bool (*isEntityInLava)(int64_t uniqueId);
    bool (*setSitting)(int64_t entityId, bool sitting);
    bool (*setTamed)(int64_t entityId, bool tamed);
    bool (*setSaddled)(int64_t entityId, bool saddled);
    size_t (*getEntityEquipmentAll)(int64_t uniqueId, MantleSlotItem* out6);
    bool (*setEntityEquipmentAll)(int64_t uniqueId, const MantleItemStack* items6);
    bool (*setMobFollowRange)(int64_t uniqueId, float range);
    bool (*setEntityAttackDamage)(int64_t uniqueId, float damage);
    bool (*setEntityArmor)(int64_t uniqueId, float armor);
    bool (*setEntityKnockbackRes)(int64_t uniqueId, float resistance);
    bool (*setArmorStandLockedSlots)(int64_t entityId, uint32_t slotMask);

    // Hybrid & Bridge Entity APIs
    bool (*setEntityScale)(int64_t uniqueId, float scale);
    bool (*setBaby)(int64_t uniqueId, bool baby);
    bool (*extinguishFire)(int64_t uniqueId);
    size_t (*getLastDamageCause)(int64_t uniqueId, char* outBuf, size_t bufSize);
    int64_t (*spawnEntityWithEquipment)(const char* dimension, const char* typeId,
                                        double x, double y, double z, const char* nameTag,
                                        const MantleItemStack* equipment6);
    size_t (*getEntityTypeCategory)(const char* typeId, char* outBuf, size_t bufSize);
    bool (*isEntityAlive)(int64_t uniqueId);
    int64_t (*launchProjectile)(int64_t shooterId, const char* projectileTypeId, float vx, float vy, float vz);
    int64_t (*getOwner)(int64_t uniqueId);
    bool (*setOwner)(int64_t uniqueId, int64_t ownerId);
    bool (*setLeashHolder)(int64_t uniqueId, int64_t holderId);
    size_t (*getPassengers)(int64_t uniqueId, int64_t* outIds, size_t maxCount);
    int64_t (*getVehicle)(int64_t uniqueId);
    bool (*setEntityVariant)(int64_t uniqueId, int32_t variant);
    bool (*setEntityColor)(int64_t uniqueId, int32_t color);
    bool (*setArmorStandPoseIndex)(int64_t uniqueId, int32_t poseIndex);
    bool (*getItemEntityStack)(int64_t itemEntityId, MantleSlotItem* outSlotItem);
    bool (*getEntityBoundingBox)(int64_t uniqueId, MantleAABB* outBox);
    bool (*getEntityHeadLocation)(int64_t uniqueId, double* outX, double* outY, double* outZ);
    bool (*getViewDirection)(int64_t uniqueId, float* outDx, float* outDy, float* outDz);
    bool (*applyImpulse)(int64_t uniqueId, float vx, float vy, float vz);
    bool (*clearVelocity)(int64_t uniqueId);
    bool (*isEntityInWater)(int64_t uniqueId);

    // Extended Entity & Mob State Controls
    bool (*setFuseTicks)(int64_t tntId, int32_t ticks);
    bool (*setCreeperPowered)(int64_t creeperId, bool powered);
    bool (*getEntityHomePos)(int64_t uniqueId, int32_t* outX, int32_t* outY, int32_t* outZ);
    bool (*setEntityHomePos)(int64_t uniqueId, int32_t x, int32_t y, int32_t z);
    bool (*getVillagerJobSite)(int64_t villagerId, int32_t* outX, int32_t* outY, int32_t* outZ);
    bool (*setProjectileDamage)(int64_t projectileId, float damage);
    bool (*setArrowPierceLevel)(int64_t arrowId, int32_t level);
    bool (*setProjectileCritical)(int64_t projectileId, bool critical);
    bool (*setCreeperIgnited)(int64_t creeperId, bool ignited);
    bool (*explodeCreeperNow)(int64_t creeperId);
    bool (*setEndermanCarriedBlock)(int64_t endermanId, const char* blockId);
    bool (*setWolfCollarColor)(int64_t wolfId, int32_t color);
    bool (*setWolfAngry)(int64_t wolfId, bool angry);
    bool (*setShulkerPeek)(int64_t shulkerId, float peek);
    bool (*setBeeAnger)(int64_t beeId, int32_t ticks);
    bool (*isInsideVehicle)(int64_t uniqueId);
    bool (*isVehicleEmpty)(int64_t vehicleId);
    bool (*setIronGolemPlayerCreated)(int64_t golemId, bool playerCreated);
    bool (*setSlimeSize)(int64_t entityId, int32_t size);
    bool (*setPhantomSize)(int64_t entityId, int32_t size);
    bool (*setWardenAnger)(int64_t wardenId, int64_t targetId, int32_t anger);
    bool (*setPiglinZombificationImmune)(int64_t entityId, bool immune);
    bool (*setGuardianElder)(int64_t entityId, bool elder);
    bool (*setSheared)(int64_t entityId, bool sheared);
    bool (*setEntityNoClip)(int64_t entityId, bool noClip);
    size_t (*getEntityCategory)(int64_t uniqueId, char* outBuf, size_t bufSize);
    bool (*setCustomProjectileVelocity)(int64_t projectileId, float vx, float vy, float vz);
    int64_t (*getProjectileShooter)(int64_t projectileId);
    bool (*isProjectileInGround)(int64_t projectileId);
    size_t (*getPaintingMotif)(int64_t entityId, char* outBuf, size_t bufSize);
    bool (*setPaintingMotif)(int64_t entityId, const char* motifName);
    bool (*setMinecartMaxSpeed)(int64_t minecartId, float maxSpeed);
    bool (*setMinecartDisplayBlock)(int64_t minecartId, const char* blockId);
    bool (*setArrowPickupStatus)(int64_t arrowId, int32_t status);
    bool (*restockVillagerTrades)(int64_t villagerId);
    bool (*setEndermanScreaming)(int64_t entityId, bool screaming);
    bool (*setShulkerColor)(int64_t shulkerId, int32_t color);
    bool (*setTropicalFishVariant)(int64_t fishId, int32_t variant);
    bool (*setHorseStyle)(int64_t horseId, int32_t style);
    int32_t (*getEntityTicksLived)(int64_t uniqueId);
    bool (*setEntityTicksLived)(int64_t uniqueId, int32_t ticks);
    bool (*isEntityPersistent)(int64_t uniqueId);
    bool (*setMobAware)(int64_t uniqueId, bool aware);
    bool (*setAllayDancing)(int64_t allayId, bool dancing);
    bool (*setSnifferState)(int64_t snifferId, int32_t state);
    bool (*setArmadilloState)(int64_t armadilloId, int32_t state);
    bool (*setCamelDashing)(int64_t camelId, bool dashing);
    int32_t (*getEntityAirSupply)(int64_t uniqueId);
    bool (*setEntityMaxAirSupply)(int64_t uniqueId, int32_t maxTicks);
    bool (*setGuardianLaserTarget)(int64_t guardianId, int64_t targetId);
    bool (*setVexLifeTicks)(int64_t vexId, int32_t ticks);
    bool (*setGoatScreaming)(int64_t goatId, bool screaming);
    bool (*setGoatHorns)(int64_t goatId, bool leftHorn, bool rightHorn);
    bool (*setBeeNectar)(int64_t beeId, bool hasNectar);
    bool (*setBeeStung)(int64_t beeId, bool hasStung);
    bool (*setEntityFireImmune)(int64_t uniqueId, bool immune);
    bool (*isEntityFireImmune)(int64_t uniqueId);
    bool (*setEndCrystalShowBase)(int64_t crystalId, bool showBase);
    bool (*setEndCrystalBeamTarget)(int64_t crystalId, int32_t x, int32_t y, int32_t z);
    bool (*setFallingBlockDropItem)(int64_t fallingId, bool dropItem);
    int32_t (*getEntityVariant)(int64_t uniqueId);
    int32_t (*getEntityColor)(int64_t uniqueId);
    bool (*addEntityVelocity)(int64_t uniqueId, float dvx, float dvy, float dvz);
    bool (*detonateFirework)(int64_t fireworkId);
    bool (*setFireworkShotAtAngle)(int64_t fireworkId, bool shotAtAngle);
    bool (*setArrowKnockbackStrength)(int64_t arrowId, int32_t level);
    bool (*setWitherInvulTicks)(int64_t witherId, int32_t ticks);
    size_t (*getEntityPassengersRecursive)(int64_t uniqueId, int64_t* outIds, size_t maxCount);
    size_t (*getEntityFacing)(int64_t uniqueId, char* outBuf, size_t bufSize);
    bool (*teleportWithVelocity)(int64_t uniqueId, const char* dimension, double x, double y, double z,
                                 float vx, float vy, float vz);
    bool (*setMobTargetPlayer)(int64_t mobId, const char* playerName);
    bool (*setThrownPotionEffect)(int64_t potionId, const char* effectId, int32_t durationTicks, int32_t amplifier);
    bool (*setZombieVillagerConversionTime)(int64_t entityId, int32_t ticks);
    bool (*setCreeperExplosionRadius)(int64_t creeperId, float radius);
    bool (*setEntityHitboxSize)(int64_t entityId, float width, float height);
    bool (*getEntityHitboxSize)(int64_t entityId, float* outWidth, float* outHeight);
    bool (*isEntityLookingAt)(int64_t entityId, double x, double y, double z, float maxAngleDeg);
    double (*getEntityDistanceSq)(int64_t entityIdA, int64_t entityIdB);
    bool (*setVillagerWillingToBreed)(int64_t villagerId, bool willing);
    bool (*setTntSourceEntity)(int64_t tntId, int64_t sourceEntityId);
    bool (*setEndermanTeleportDisabled)(int64_t endermanId, bool disabled);
    float (*getAttributeBase)(int64_t uniqueId, const char* attrName);
    bool (*resetAttribute)(int64_t uniqueId, const char* attrName);
    double (*getEntitySpeed)(int64_t uniqueId);
    bool (*isEntityMoving)(int64_t uniqueId);
    // Scoreboard tag enumeration
    size_t (*getScoreboardTags)(int64_t uniqueId, MantleStringVisitorCallback cb, void* userData);

    // Per-viewer floating text / hologram controls
    bool (*moveFloatingText)(int64_t holoId, const char* dimension, double x, double y, double z);
    bool (*showFloatingTextTo)(int64_t holoId, const char* viewerPlayer);
    bool (*hideFloatingTextFrom)(int64_t holoId, const char* viewerPlayer);
    bool (*updateFloatingTextFor)(int64_t holoId, const char* viewerPlayer, const char* text);
    bool (*getFloatingTextInfo)(int64_t holoId, MantleFloatingTextInfo* outInfo);
    size_t (*listFloatingTexts)(int64_t* outIds, size_t maxCount);
    size_t (*clearPluginFloatingTexts)(const char* pluginName);

    // Clickable & scaled floating text holograms
    bool (*setFloatingTextScale)(int64_t holoId, float scale);
    bool (*setFloatingTextClickable)(int64_t holoId, float hitboxWidth, float hitboxHeight);
} MantleEntityApi;

#ifdef __cplusplus
}
#endif
