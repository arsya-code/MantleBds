// Auto-generated C++17 SDK parity extension for EntityManager (MantleEntityApi)
// Included directly inside class EntityManager in MantleAPI.hpp

    bool setFireTicks(int64_t uniqueId, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setFireTicks) + sizeof(api_->setFireTicks) || !api_->setFireTicks) return false;
        return api_->setFireTicks(uniqueId, ticks);
    }

    bool addPassenger(int64_t vehicleUniqueId, int64_t passengerUniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, addPassenger) + sizeof(api_->addPassenger) || !api_->addPassenger) return false;
        return api_->addPassenger(vehicleUniqueId, passengerUniqueId);
    }

    bool ejectPassengers(int64_t vehicleUniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, ejectPassengers) + sizeof(api_->ejectPassengers) || !api_->ejectPassengers) return false;
        return api_->ejectPassengers(vehicleUniqueId);
    }

    bool hasEntityEffect(int64_t uniqueId, const std::string& effectId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, hasEntityEffect) + sizeof(api_->hasEntityEffect) || !api_->hasEntityEffect) return false;
        return api_->hasEntityEffect(uniqueId, effectId.c_str());
    }

    bool setEntityRotation(int64_t uniqueId, float yaw, float pitch) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityRotation) + sizeof(api_->setEntityRotation) || !api_->setEntityRotation) return false;
        return api_->setEntityRotation(uniqueId, yaw, pitch);
    }

    bool getEntityRotation(int64_t uniqueId, float* outYaw, float* outPitch) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityRotation) + sizeof(api_->getEntityRotation) || !api_->getEntityRotation) return false;
        return api_->getEntityRotation(uniqueId, outYaw, outPitch);
    }

    bool isInvisible(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isInvisible) + sizeof(api_->isInvisible) || !api_->isInvisible) return false;
        return api_->isInvisible(uniqueId);
    }

    bool setCustomNameVisible(int64_t uniqueId, bool visible) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setCustomNameVisible) + sizeof(api_->setCustomNameVisible) || !api_->setCustomNameVisible) return false;
        return api_->setCustomNameVisible(uniqueId, visible);
    }

    int64_t getMobTarget(int64_t mobUniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getMobTarget) + sizeof(api_->getMobTarget) || !api_->getMobTarget) return 0;
        return api_->getMobTarget(mobUniqueId);
    }

    bool setMobTarget(int64_t mobUniqueId, int64_t targetUniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setMobTarget) + sizeof(api_->setMobTarget) || !api_->setMobTarget) return false;
        return api_->setMobTarget(mobUniqueId, targetUniqueId);
    }

    bool setCollidable(int64_t uniqueId, bool collidable) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setCollidable) + sizeof(api_->setCollidable) || !api_->setCollidable) return false;
        return api_->setCollidable(uniqueId, collidable);
    }

    MantleSpawnReason getEntitySpawnReason(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntitySpawnReason) + sizeof(api_->getEntitySpawnReason) || !api_->getEntitySpawnReason) return static_cast<MantleSpawnReason>(0);
        return api_->getEntitySpawnReason(uniqueId);
    }

    bool moveEntityTo(int64_t mobId, double x, double y, double z, float speed) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, moveEntityTo) + sizeof(api_->moveEntityTo) || !api_->moveEntityTo) return false;
        return api_->moveEntityTo(mobId, x, y, z, speed);
    }

    bool hasLineOfSight(int64_t entityId, int64_t targetId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, hasLineOfSight) + sizeof(api_->hasLineOfSight) || !api_->hasLineOfSight) return false;
        return api_->hasLineOfSight(entityId, targetId);
    }

    bool setItemPickupDelay(int64_t itemEntityId, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setItemPickupDelay) + sizeof(api_->setItemPickupDelay) || !api_->setItemPickupDelay) return false;
        return api_->setItemPickupDelay(itemEntityId, ticks);
    }

    bool setItemOwner(int64_t itemEntityId, const std::string& xuid) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setItemOwner) + sizeof(api_->setItemOwner) || !api_->setItemOwner) return false;
        return api_->setItemOwner(itemEntityId, xuid.c_str());
    }

    bool setVillagerProfession(int64_t entityId, int32_t profession) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setVillagerProfession) + sizeof(api_->setVillagerProfession) || !api_->setVillagerProfession) return false;
        return api_->setVillagerProfession(entityId, profession);
    }

    bool setVillagerLevel(int64_t entityId, int32_t level) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setVillagerLevel) + sizeof(api_->setVillagerLevel) || !api_->setVillagerLevel) return false;
        return api_->setVillagerLevel(entityId, level);
    }

    bool setVillagerExperience(int64_t entityId, int32_t xp) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setVillagerExperience) + sizeof(api_->setVillagerExperience) || !api_->setVillagerExperience) return false;
        return api_->setVillagerExperience(entityId, xp);
    }

    bool setVillagerBiomeType(int64_t entityId, int32_t biomeType) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setVillagerBiomeType) + sizeof(api_->setVillagerBiomeType) || !api_->setVillagerBiomeType) return false;
        return api_->setVillagerBiomeType(entityId, biomeType);
    }

    bool isSilent(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isSilent) + sizeof(api_->isSilent) || !api_->isSilent) return false;
        return api_->isSilent(uniqueId);
    }

    float getEntityMaxHealth(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityMaxHealth) + sizeof(api_->getEntityMaxHealth) || !api_->getEntityMaxHealth) return 0;
        return api_->getEntityMaxHealth(uniqueId);
    }

    int32_t getEntityAge(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityAge) + sizeof(api_->getEntityAge) || !api_->getEntityAge) return 0;
        return api_->getEntityAge(uniqueId);
    }

    bool setEntityAge(int64_t uniqueId, int32_t ageTicks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityAge) + sizeof(api_->setEntityAge) || !api_->setEntityAge) return false;
        return api_->setEntityAge(uniqueId, ageTicks);
    }

    size_t getNearbyEntitiesBox(int64_t entityId, double rx, double ry, double rz, MantleEntitySnapshot* outArray, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getNearbyEntitiesBox) + sizeof(api_->getNearbyEntitiesBox) || !api_->getNearbyEntitiesBox) return 0;
        return api_->getNearbyEntitiesBox(entityId, rx, ry, rz, outArray, maxCount);
    }

    bool ejectVehicle(int64_t passengerUniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, ejectVehicle) + sizeof(api_->ejectVehicle) || !api_->ejectVehicle) return false;
        return api_->ejectVehicle(passengerUniqueId);
    }

    bool isEntityDead(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityDead) + sizeof(api_->isEntityDead) || !api_->isEntityDead) return false;
        return api_->isEntityDead(uniqueId);
    }

    bool isEntityOnGround(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityOnGround) + sizeof(api_->isEntityOnGround) || !api_->isEntityOnGround) return false;
        return api_->isEntityOnGround(uniqueId);
    }

    bool setArmorStandFlags(int64_t entityId, bool isSmall, bool showArms, bool isMarker, bool noBasePlate) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setArmorStandFlags) + sizeof(api_->setArmorStandFlags) || !api_->setArmorStandFlags) return false;
        return api_->setArmorStandFlags(entityId, isSmall, showArms, isMarker, noBasePlate);
    }

    bool getEntityGravity(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityGravity) + sizeof(api_->getEntityGravity) || !api_->getEntityGravity) return false;
        return api_->getEntityGravity(uniqueId);
    }

    bool isEntitySwimming(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntitySwimming) + sizeof(api_->isEntitySwimming) || !api_->isEntitySwimming) return false;
        return api_->isEntitySwimming(uniqueId);
    }

    bool isEntityGliding(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityGliding) + sizeof(api_->isEntityGliding) || !api_->isEntityGliding) return false;
        return api_->isEntityGliding(uniqueId);
    }

    bool isEntityInLava(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityInLava) + sizeof(api_->isEntityInLava) || !api_->isEntityInLava) return false;
        return api_->isEntityInLava(uniqueId);
    }

    bool setSitting(int64_t entityId, bool sitting) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setSitting) + sizeof(api_->setSitting) || !api_->setSitting) return false;
        return api_->setSitting(entityId, sitting);
    }

    bool setTamed(int64_t entityId, bool tamed) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setTamed) + sizeof(api_->setTamed) || !api_->setTamed) return false;
        return api_->setTamed(entityId, tamed);
    }

    bool setSaddled(int64_t entityId, bool saddled) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setSaddled) + sizeof(api_->setSaddled) || !api_->setSaddled) return false;
        return api_->setSaddled(entityId, saddled);
    }

    size_t getEntityEquipmentAll(int64_t uniqueId, MantleSlotItem* out6) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityEquipmentAll) + sizeof(api_->getEntityEquipmentAll) || !api_->getEntityEquipmentAll) return 0;
        return api_->getEntityEquipmentAll(uniqueId, out6);
    }

    bool setEntityEquipmentAll(int64_t uniqueId, const MantleItemStack* items6) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityEquipmentAll) + sizeof(api_->setEntityEquipmentAll) || !api_->setEntityEquipmentAll) return false;
        return api_->setEntityEquipmentAll(uniqueId, items6);
    }

    bool setMobFollowRange(int64_t uniqueId, float range) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setMobFollowRange) + sizeof(api_->setMobFollowRange) || !api_->setMobFollowRange) return false;
        return api_->setMobFollowRange(uniqueId, range);
    }

    bool setEntityAttackDamage(int64_t uniqueId, float damage) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityAttackDamage) + sizeof(api_->setEntityAttackDamage) || !api_->setEntityAttackDamage) return false;
        return api_->setEntityAttackDamage(uniqueId, damage);
    }

    bool setEntityArmor(int64_t uniqueId, float armor) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityArmor) + sizeof(api_->setEntityArmor) || !api_->setEntityArmor) return false;
        return api_->setEntityArmor(uniqueId, armor);
    }

    bool setEntityKnockbackRes(int64_t uniqueId, float resistance) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityKnockbackRes) + sizeof(api_->setEntityKnockbackRes) || !api_->setEntityKnockbackRes) return false;
        return api_->setEntityKnockbackRes(uniqueId, resistance);
    }

    bool setArmorStandLockedSlots(int64_t entityId, uint32_t slotMask) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setArmorStandLockedSlots) + sizeof(api_->setArmorStandLockedSlots) || !api_->setArmorStandLockedSlots) return false;
        return api_->setArmorStandLockedSlots(entityId, slotMask);
    }

    bool setBaby(int64_t uniqueId, bool baby) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setBaby) + sizeof(api_->setBaby) || !api_->setBaby) return false;
        return api_->setBaby(uniqueId, baby);
    }

    bool extinguishFire(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, extinguishFire) + sizeof(api_->extinguishFire) || !api_->extinguishFire) return false;
        return api_->extinguishFire(uniqueId);
    }

    std::string getLastDamageCause(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getLastDamageCause) + sizeof(api_->getLastDamageCause) || !api_->getLastDamageCause) return {};
        char buf[4096] = {};
        const size_t n = api_->getLastDamageCause(uniqueId, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    int64_t spawnEntityWithEquipment(const std::string& dimension, const std::string& typeId, double x, double y, double z, const std::string& nameTag, const MantleItemStack* equipment6) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, spawnEntityWithEquipment) + sizeof(api_->spawnEntityWithEquipment) || !api_->spawnEntityWithEquipment) return 0;
        return api_->spawnEntityWithEquipment(dimension.c_str(), typeId.c_str(), x, y, z, nameTag.c_str(), equipment6);
    }

    std::string getEntityTypeCategory(const std::string& typeId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityTypeCategory) + sizeof(api_->getEntityTypeCategory) || !api_->getEntityTypeCategory) return {};
        char buf[4096] = {};
        const size_t n = api_->getEntityTypeCategory(typeId.c_str(), buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    int64_t getOwner(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getOwner) + sizeof(api_->getOwner) || !api_->getOwner) return 0;
        return api_->getOwner(uniqueId);
    }

    bool setOwner(int64_t uniqueId, int64_t ownerId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setOwner) + sizeof(api_->setOwner) || !api_->setOwner) return false;
        return api_->setOwner(uniqueId, ownerId);
    }

    bool setLeashHolder(int64_t uniqueId, int64_t holderId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setLeashHolder) + sizeof(api_->setLeashHolder) || !api_->setLeashHolder) return false;
        return api_->setLeashHolder(uniqueId, holderId);
    }

    int64_t getVehicle(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getVehicle) + sizeof(api_->getVehicle) || !api_->getVehicle) return 0;
        return api_->getVehicle(uniqueId);
    }

    bool setEntityVariant(int64_t uniqueId, int32_t variant) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityVariant) + sizeof(api_->setEntityVariant) || !api_->setEntityVariant) return false;
        return api_->setEntityVariant(uniqueId, variant);
    }

    bool setEntityColor(int64_t uniqueId, int32_t color) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityColor) + sizeof(api_->setEntityColor) || !api_->setEntityColor) return false;
        return api_->setEntityColor(uniqueId, color);
    }

    bool setArmorStandPoseIndex(int64_t uniqueId, int32_t poseIndex) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setArmorStandPoseIndex) + sizeof(api_->setArmorStandPoseIndex) || !api_->setArmorStandPoseIndex) return false;
        return api_->setArmorStandPoseIndex(uniqueId, poseIndex);
    }

    bool getItemEntityStack(int64_t itemEntityId, MantleSlotItem* outSlotItem) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getItemEntityStack) + sizeof(api_->getItemEntityStack) || !api_->getItemEntityStack) return false;
        return api_->getItemEntityStack(itemEntityId, outSlotItem);
    }

    bool getEntityBoundingBox(int64_t uniqueId, MantleAABB* outBox) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityBoundingBox) + sizeof(api_->getEntityBoundingBox) || !api_->getEntityBoundingBox) return false;
        return api_->getEntityBoundingBox(uniqueId, outBox);
    }

    bool getEntityHeadLocation(int64_t uniqueId, double* outX, double* outY, double* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityHeadLocation) + sizeof(api_->getEntityHeadLocation) || !api_->getEntityHeadLocation) return false;
        return api_->getEntityHeadLocation(uniqueId, outX, outY, outZ);
    }

    bool getViewDirection(int64_t uniqueId, float* outDx, float* outDy, float* outDz) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getViewDirection) + sizeof(api_->getViewDirection) || !api_->getViewDirection) return false;
        return api_->getViewDirection(uniqueId, outDx, outDy, outDz);
    }

    bool clearVelocity(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, clearVelocity) + sizeof(api_->clearVelocity) || !api_->clearVelocity) return false;
        return api_->clearVelocity(uniqueId);
    }

    bool isEntityInWater(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityInWater) + sizeof(api_->isEntityInWater) || !api_->isEntityInWater) return false;
        return api_->isEntityInWater(uniqueId);
    }

    bool setFuseTicks(int64_t tntId, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setFuseTicks) + sizeof(api_->setFuseTicks) || !api_->setFuseTicks) return false;
        return api_->setFuseTicks(tntId, ticks);
    }

    bool setCreeperPowered(int64_t creeperId, bool powered) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setCreeperPowered) + sizeof(api_->setCreeperPowered) || !api_->setCreeperPowered) return false;
        return api_->setCreeperPowered(creeperId, powered);
    }

    bool getEntityHomePos(int64_t uniqueId, int32_t* outX, int32_t* outY, int32_t* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityHomePos) + sizeof(api_->getEntityHomePos) || !api_->getEntityHomePos) return false;
        return api_->getEntityHomePos(uniqueId, outX, outY, outZ);
    }

    bool setEntityHomePos(int64_t uniqueId, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityHomePos) + sizeof(api_->setEntityHomePos) || !api_->setEntityHomePos) return false;
        return api_->setEntityHomePos(uniqueId, x, y, z);
    }

    bool getVillagerJobSite(int64_t villagerId, int32_t* outX, int32_t* outY, int32_t* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getVillagerJobSite) + sizeof(api_->getVillagerJobSite) || !api_->getVillagerJobSite) return false;
        return api_->getVillagerJobSite(villagerId, outX, outY, outZ);
    }

    bool setProjectileDamage(int64_t projectileId, float damage) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setProjectileDamage) + sizeof(api_->setProjectileDamage) || !api_->setProjectileDamage) return false;
        return api_->setProjectileDamage(projectileId, damage);
    }

    bool setArrowPierceLevel(int64_t arrowId, int32_t level) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setArrowPierceLevel) + sizeof(api_->setArrowPierceLevel) || !api_->setArrowPierceLevel) return false;
        return api_->setArrowPierceLevel(arrowId, level);
    }

    bool setProjectileCritical(int64_t projectileId, bool critical) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setProjectileCritical) + sizeof(api_->setProjectileCritical) || !api_->setProjectileCritical) return false;
        return api_->setProjectileCritical(projectileId, critical);
    }

    bool setCreeperIgnited(int64_t creeperId, bool ignited) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setCreeperIgnited) + sizeof(api_->setCreeperIgnited) || !api_->setCreeperIgnited) return false;
        return api_->setCreeperIgnited(creeperId, ignited);
    }

    bool explodeCreeperNow(int64_t creeperId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, explodeCreeperNow) + sizeof(api_->explodeCreeperNow) || !api_->explodeCreeperNow) return false;
        return api_->explodeCreeperNow(creeperId);
    }

    bool setEndermanCarriedBlock(int64_t endermanId, const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEndermanCarriedBlock) + sizeof(api_->setEndermanCarriedBlock) || !api_->setEndermanCarriedBlock) return false;
        return api_->setEndermanCarriedBlock(endermanId, blockId.c_str());
    }

    bool setWolfCollarColor(int64_t wolfId, int32_t color) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setWolfCollarColor) + sizeof(api_->setWolfCollarColor) || !api_->setWolfCollarColor) return false;
        return api_->setWolfCollarColor(wolfId, color);
    }

    bool setWolfAngry(int64_t wolfId, bool angry) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setWolfAngry) + sizeof(api_->setWolfAngry) || !api_->setWolfAngry) return false;
        return api_->setWolfAngry(wolfId, angry);
    }

    bool setShulkerPeek(int64_t shulkerId, float peek) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setShulkerPeek) + sizeof(api_->setShulkerPeek) || !api_->setShulkerPeek) return false;
        return api_->setShulkerPeek(shulkerId, peek);
    }

    bool setBeeAnger(int64_t beeId, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setBeeAnger) + sizeof(api_->setBeeAnger) || !api_->setBeeAnger) return false;
        return api_->setBeeAnger(beeId, ticks);
    }

    bool isInsideVehicle(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isInsideVehicle) + sizeof(api_->isInsideVehicle) || !api_->isInsideVehicle) return false;
        return api_->isInsideVehicle(uniqueId);
    }

    bool isVehicleEmpty(int64_t vehicleId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isVehicleEmpty) + sizeof(api_->isVehicleEmpty) || !api_->isVehicleEmpty) return false;
        return api_->isVehicleEmpty(vehicleId);
    }

    bool setIronGolemPlayerCreated(int64_t golemId, bool playerCreated) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setIronGolemPlayerCreated) + sizeof(api_->setIronGolemPlayerCreated) || !api_->setIronGolemPlayerCreated) return false;
        return api_->setIronGolemPlayerCreated(golemId, playerCreated);
    }

    bool setSlimeSize(int64_t entityId, int32_t size) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setSlimeSize) + sizeof(api_->setSlimeSize) || !api_->setSlimeSize) return false;
        return api_->setSlimeSize(entityId, size);
    }

    bool setPhantomSize(int64_t entityId, int32_t size) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setPhantomSize) + sizeof(api_->setPhantomSize) || !api_->setPhantomSize) return false;
        return api_->setPhantomSize(entityId, size);
    }

    bool setWardenAnger(int64_t wardenId, int64_t targetId, int32_t anger) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setWardenAnger) + sizeof(api_->setWardenAnger) || !api_->setWardenAnger) return false;
        return api_->setWardenAnger(wardenId, targetId, anger);
    }

    bool setPiglinZombificationImmune(int64_t entityId, bool immune) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setPiglinZombificationImmune) + sizeof(api_->setPiglinZombificationImmune) || !api_->setPiglinZombificationImmune) return false;
        return api_->setPiglinZombificationImmune(entityId, immune);
    }

    bool setGuardianElder(int64_t entityId, bool elder) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setGuardianElder) + sizeof(api_->setGuardianElder) || !api_->setGuardianElder) return false;
        return api_->setGuardianElder(entityId, elder);
    }

    bool setSheared(int64_t entityId, bool sheared) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setSheared) + sizeof(api_->setSheared) || !api_->setSheared) return false;
        return api_->setSheared(entityId, sheared);
    }

    bool setEntityNoClip(int64_t entityId, bool noClip) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityNoClip) + sizeof(api_->setEntityNoClip) || !api_->setEntityNoClip) return false;
        return api_->setEntityNoClip(entityId, noClip);
    }

    std::string getEntityCategory(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityCategory) + sizeof(api_->getEntityCategory) || !api_->getEntityCategory) return {};
        char buf[4096] = {};
        const size_t n = api_->getEntityCategory(uniqueId, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool setCustomProjectileVelocity(int64_t projectileId, float vx, float vy, float vz) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setCustomProjectileVelocity) + sizeof(api_->setCustomProjectileVelocity) || !api_->setCustomProjectileVelocity) return false;
        return api_->setCustomProjectileVelocity(projectileId, vx, vy, vz);
    }

    int64_t getProjectileShooter(int64_t projectileId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getProjectileShooter) + sizeof(api_->getProjectileShooter) || !api_->getProjectileShooter) return 0;
        return api_->getProjectileShooter(projectileId);
    }

    bool isProjectileInGround(int64_t projectileId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isProjectileInGround) + sizeof(api_->isProjectileInGround) || !api_->isProjectileInGround) return false;
        return api_->isProjectileInGround(projectileId);
    }

    std::string getPaintingMotif(int64_t entityId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getPaintingMotif) + sizeof(api_->getPaintingMotif) || !api_->getPaintingMotif) return {};
        char buf[4096] = {};
        const size_t n = api_->getPaintingMotif(entityId, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool setPaintingMotif(int64_t entityId, const std::string& motifName) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setPaintingMotif) + sizeof(api_->setPaintingMotif) || !api_->setPaintingMotif) return false;
        return api_->setPaintingMotif(entityId, motifName.c_str());
    }

    bool setMinecartMaxSpeed(int64_t minecartId, float maxSpeed) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setMinecartMaxSpeed) + sizeof(api_->setMinecartMaxSpeed) || !api_->setMinecartMaxSpeed) return false;
        return api_->setMinecartMaxSpeed(minecartId, maxSpeed);
    }

    bool setMinecartDisplayBlock(int64_t minecartId, const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setMinecartDisplayBlock) + sizeof(api_->setMinecartDisplayBlock) || !api_->setMinecartDisplayBlock) return false;
        return api_->setMinecartDisplayBlock(minecartId, blockId.c_str());
    }

    bool setArrowPickupStatus(int64_t arrowId, int32_t status) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setArrowPickupStatus) + sizeof(api_->setArrowPickupStatus) || !api_->setArrowPickupStatus) return false;
        return api_->setArrowPickupStatus(arrowId, status);
    }

    bool restockVillagerTrades(int64_t villagerId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, restockVillagerTrades) + sizeof(api_->restockVillagerTrades) || !api_->restockVillagerTrades) return false;
        return api_->restockVillagerTrades(villagerId);
    }

    bool setEndermanScreaming(int64_t entityId, bool screaming) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEndermanScreaming) + sizeof(api_->setEndermanScreaming) || !api_->setEndermanScreaming) return false;
        return api_->setEndermanScreaming(entityId, screaming);
    }

    bool setShulkerColor(int64_t shulkerId, int32_t color) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setShulkerColor) + sizeof(api_->setShulkerColor) || !api_->setShulkerColor) return false;
        return api_->setShulkerColor(shulkerId, color);
    }

    bool setTropicalFishVariant(int64_t fishId, int32_t variant) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setTropicalFishVariant) + sizeof(api_->setTropicalFishVariant) || !api_->setTropicalFishVariant) return false;
        return api_->setTropicalFishVariant(fishId, variant);
    }

    bool setHorseStyle(int64_t horseId, int32_t style) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setHorseStyle) + sizeof(api_->setHorseStyle) || !api_->setHorseStyle) return false;
        return api_->setHorseStyle(horseId, style);
    }

    int32_t getEntityTicksLived(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityTicksLived) + sizeof(api_->getEntityTicksLived) || !api_->getEntityTicksLived) return 0;
        return api_->getEntityTicksLived(uniqueId);
    }

    bool setEntityTicksLived(int64_t uniqueId, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityTicksLived) + sizeof(api_->setEntityTicksLived) || !api_->setEntityTicksLived) return false;
        return api_->setEntityTicksLived(uniqueId, ticks);
    }

    bool isEntityPersistent(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityPersistent) + sizeof(api_->isEntityPersistent) || !api_->isEntityPersistent) return false;
        return api_->isEntityPersistent(uniqueId);
    }

    bool setMobAware(int64_t uniqueId, bool aware) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setMobAware) + sizeof(api_->setMobAware) || !api_->setMobAware) return false;
        return api_->setMobAware(uniqueId, aware);
    }

    bool setAllayDancing(int64_t allayId, bool dancing) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setAllayDancing) + sizeof(api_->setAllayDancing) || !api_->setAllayDancing) return false;
        return api_->setAllayDancing(allayId, dancing);
    }

    bool setSnifferState(int64_t snifferId, int32_t state) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setSnifferState) + sizeof(api_->setSnifferState) || !api_->setSnifferState) return false;
        return api_->setSnifferState(snifferId, state);
    }

    bool setArmadilloState(int64_t armadilloId, int32_t state) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setArmadilloState) + sizeof(api_->setArmadilloState) || !api_->setArmadilloState) return false;
        return api_->setArmadilloState(armadilloId, state);
    }

    bool setCamelDashing(int64_t camelId, bool dashing) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setCamelDashing) + sizeof(api_->setCamelDashing) || !api_->setCamelDashing) return false;
        return api_->setCamelDashing(camelId, dashing);
    }

    int32_t getEntityAirSupply(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityAirSupply) + sizeof(api_->getEntityAirSupply) || !api_->getEntityAirSupply) return 0;
        return api_->getEntityAirSupply(uniqueId);
    }

    bool setEntityMaxAirSupply(int64_t uniqueId, int32_t maxTicks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityMaxAirSupply) + sizeof(api_->setEntityMaxAirSupply) || !api_->setEntityMaxAirSupply) return false;
        return api_->setEntityMaxAirSupply(uniqueId, maxTicks);
    }

    bool setGuardianLaserTarget(int64_t guardianId, int64_t targetId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setGuardianLaserTarget) + sizeof(api_->setGuardianLaserTarget) || !api_->setGuardianLaserTarget) return false;
        return api_->setGuardianLaserTarget(guardianId, targetId);
    }

    bool setVexLifeTicks(int64_t vexId, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setVexLifeTicks) + sizeof(api_->setVexLifeTicks) || !api_->setVexLifeTicks) return false;
        return api_->setVexLifeTicks(vexId, ticks);
    }

    bool setGoatScreaming(int64_t goatId, bool screaming) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setGoatScreaming) + sizeof(api_->setGoatScreaming) || !api_->setGoatScreaming) return false;
        return api_->setGoatScreaming(goatId, screaming);
    }

    bool setGoatHorns(int64_t goatId, bool leftHorn, bool rightHorn) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setGoatHorns) + sizeof(api_->setGoatHorns) || !api_->setGoatHorns) return false;
        return api_->setGoatHorns(goatId, leftHorn, rightHorn);
    }

    bool setBeeNectar(int64_t beeId, bool hasNectar) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setBeeNectar) + sizeof(api_->setBeeNectar) || !api_->setBeeNectar) return false;
        return api_->setBeeNectar(beeId, hasNectar);
    }

    bool setBeeStung(int64_t beeId, bool hasStung) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setBeeStung) + sizeof(api_->setBeeStung) || !api_->setBeeStung) return false;
        return api_->setBeeStung(beeId, hasStung);
    }

    bool setEntityFireImmune(int64_t uniqueId, bool immune) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityFireImmune) + sizeof(api_->setEntityFireImmune) || !api_->setEntityFireImmune) return false;
        return api_->setEntityFireImmune(uniqueId, immune);
    }

    bool isEntityFireImmune(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityFireImmune) + sizeof(api_->isEntityFireImmune) || !api_->isEntityFireImmune) return false;
        return api_->isEntityFireImmune(uniqueId);
    }

    bool setEndCrystalShowBase(int64_t crystalId, bool showBase) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEndCrystalShowBase) + sizeof(api_->setEndCrystalShowBase) || !api_->setEndCrystalShowBase) return false;
        return api_->setEndCrystalShowBase(crystalId, showBase);
    }

    bool setEndCrystalBeamTarget(int64_t crystalId, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEndCrystalBeamTarget) + sizeof(api_->setEndCrystalBeamTarget) || !api_->setEndCrystalBeamTarget) return false;
        return api_->setEndCrystalBeamTarget(crystalId, x, y, z);
    }

    bool setFallingBlockDropItem(int64_t fallingId, bool dropItem) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setFallingBlockDropItem) + sizeof(api_->setFallingBlockDropItem) || !api_->setFallingBlockDropItem) return false;
        return api_->setFallingBlockDropItem(fallingId, dropItem);
    }

    int32_t getEntityVariant(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityVariant) + sizeof(api_->getEntityVariant) || !api_->getEntityVariant) return 0;
        return api_->getEntityVariant(uniqueId);
    }

    int32_t getEntityColor(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityColor) + sizeof(api_->getEntityColor) || !api_->getEntityColor) return 0;
        return api_->getEntityColor(uniqueId);
    }

    bool addEntityVelocity(int64_t uniqueId, float dvx, float dvy, float dvz) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, addEntityVelocity) + sizeof(api_->addEntityVelocity) || !api_->addEntityVelocity) return false;
        return api_->addEntityVelocity(uniqueId, dvx, dvy, dvz);
    }

    bool detonateFirework(int64_t fireworkId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, detonateFirework) + sizeof(api_->detonateFirework) || !api_->detonateFirework) return false;
        return api_->detonateFirework(fireworkId);
    }

    bool setFireworkShotAtAngle(int64_t fireworkId, bool shotAtAngle) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setFireworkShotAtAngle) + sizeof(api_->setFireworkShotAtAngle) || !api_->setFireworkShotAtAngle) return false;
        return api_->setFireworkShotAtAngle(fireworkId, shotAtAngle);
    }

    bool setArrowKnockbackStrength(int64_t arrowId, int32_t level) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setArrowKnockbackStrength) + sizeof(api_->setArrowKnockbackStrength) || !api_->setArrowKnockbackStrength) return false;
        return api_->setArrowKnockbackStrength(arrowId, level);
    }

    bool setWitherInvulTicks(int64_t witherId, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setWitherInvulTicks) + sizeof(api_->setWitherInvulTicks) || !api_->setWitherInvulTicks) return false;
        return api_->setWitherInvulTicks(witherId, ticks);
    }

    size_t getEntityPassengersRecursive(int64_t uniqueId, int64_t* outIds, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityPassengersRecursive) + sizeof(api_->getEntityPassengersRecursive) || !api_->getEntityPassengersRecursive) return 0;
        return api_->getEntityPassengersRecursive(uniqueId, outIds, maxCount);
    }

    std::string getEntityFacing(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityFacing) + sizeof(api_->getEntityFacing) || !api_->getEntityFacing) return {};
        char buf[4096] = {};
        const size_t n = api_->getEntityFacing(uniqueId, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool teleportWithVelocity(int64_t uniqueId, const std::string& dimension, double x, double y, double z, float vx, float vy, float vz) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, teleportWithVelocity) + sizeof(api_->teleportWithVelocity) || !api_->teleportWithVelocity) return false;
        return api_->teleportWithVelocity(uniqueId, dimension.c_str(), x, y, z, vx, vy, vz);
    }

    bool setMobTargetPlayer(int64_t mobId, const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setMobTargetPlayer) + sizeof(api_->setMobTargetPlayer) || !api_->setMobTargetPlayer) return false;
        return api_->setMobTargetPlayer(mobId, playerName.c_str());
    }

    bool setThrownPotionEffect(int64_t potionId, const std::string& effectId, int32_t durationTicks, int32_t amplifier) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setThrownPotionEffect) + sizeof(api_->setThrownPotionEffect) || !api_->setThrownPotionEffect) return false;
        return api_->setThrownPotionEffect(potionId, effectId.c_str(), durationTicks, amplifier);
    }

    bool setZombieVillagerConversionTime(int64_t entityId, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setZombieVillagerConversionTime) + sizeof(api_->setZombieVillagerConversionTime) || !api_->setZombieVillagerConversionTime) return false;
        return api_->setZombieVillagerConversionTime(entityId, ticks);
    }

    bool setCreeperExplosionRadius(int64_t creeperId, float radius) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setCreeperExplosionRadius) + sizeof(api_->setCreeperExplosionRadius) || !api_->setCreeperExplosionRadius) return false;
        return api_->setCreeperExplosionRadius(creeperId, radius);
    }

    bool setEntityHitboxSize(int64_t entityId, float width, float height) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityHitboxSize) + sizeof(api_->setEntityHitboxSize) || !api_->setEntityHitboxSize) return false;
        return api_->setEntityHitboxSize(entityId, width, height);
    }

    bool getEntityHitboxSize(int64_t entityId, float* outWidth, float* outHeight) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityHitboxSize) + sizeof(api_->getEntityHitboxSize) || !api_->getEntityHitboxSize) return false;
        return api_->getEntityHitboxSize(entityId, outWidth, outHeight);
    }

    bool isEntityLookingAt(int64_t entityId, double x, double y, double z, float maxAngleDeg) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityLookingAt) + sizeof(api_->isEntityLookingAt) || !api_->isEntityLookingAt) return false;
        return api_->isEntityLookingAt(entityId, x, y, z, maxAngleDeg);
    }

    double getEntityDistanceSq(int64_t entityIdA, int64_t entityIdB) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityDistanceSq) + sizeof(api_->getEntityDistanceSq) || !api_->getEntityDistanceSq) return 0;
        return api_->getEntityDistanceSq(entityIdA, entityIdB);
    }

    bool setVillagerWillingToBreed(int64_t villagerId, bool willing) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setVillagerWillingToBreed) + sizeof(api_->setVillagerWillingToBreed) || !api_->setVillagerWillingToBreed) return false;
        return api_->setVillagerWillingToBreed(villagerId, willing);
    }

    bool setTntSourceEntity(int64_t tntId, int64_t sourceEntityId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setTntSourceEntity) + sizeof(api_->setTntSourceEntity) || !api_->setTntSourceEntity) return false;
        return api_->setTntSourceEntity(tntId, sourceEntityId);
    }

    bool setEndermanTeleportDisabled(int64_t endermanId, bool disabled) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEndermanTeleportDisabled) + sizeof(api_->setEndermanTeleportDisabled) || !api_->setEndermanTeleportDisabled) return false;
        return api_->setEndermanTeleportDisabled(endermanId, disabled);
    }

    float getAttributeBase(int64_t uniqueId, const std::string& attrName) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getAttributeBase) + sizeof(api_->getAttributeBase) || !api_->getAttributeBase) return 0;
        return api_->getAttributeBase(uniqueId, attrName.c_str());
    }

    bool resetAttribute(int64_t uniqueId, const std::string& attrName) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, resetAttribute) + sizeof(api_->resetAttribute) || !api_->resetAttribute) return false;
        return api_->resetAttribute(uniqueId, attrName.c_str());
    }

    double getEntitySpeed(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntitySpeed) + sizeof(api_->getEntitySpeed) || !api_->getEntitySpeed) return 0;
        return api_->getEntitySpeed(uniqueId);
    }

    bool isEntityMoving(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityMoving) + sizeof(api_->isEntityMoving) || !api_->isEntityMoving) return false;
        return api_->isEntityMoving(uniqueId);
    }
