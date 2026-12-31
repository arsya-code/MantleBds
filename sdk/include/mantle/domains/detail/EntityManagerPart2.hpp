    bool extinguishFire(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, extinguishFire), &MantleEntityApi::extinguishFire)) return false;
        return api_->extinguishFire(uniqueId);
    }

    std::string getLastDamageCause(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getLastDamageCause), &MantleEntityApi::getLastDamageCause)) return {};
        return detail::readCStringTwoCall([this, uniqueId](char* buf, size_t cap) { return api_->getLastDamageCause(uniqueId, buf, cap); });
    }

    int64_t spawnEntityWithEquipment(const std::string& dimension, const std::string& typeId, double x, double y, double z, const std::string& nameTag, const MantleItemStack* equipment6) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, spawnEntityWithEquipment), &MantleEntityApi::spawnEntityWithEquipment)) return 0;
        return api_->spawnEntityWithEquipment(dimension.c_str(), typeId.c_str(), x, y, z, nameTag.c_str(), equipment6);
    }

    std::string getEntityTypeCategory(const std::string& typeId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityTypeCategory), &MantleEntityApi::getEntityTypeCategory)) return {};
        return detail::readCStringTwoCall([this, &typeId](char* buf, size_t cap) { return api_->getEntityTypeCategory(typeId.c_str(), buf, cap); });
    }

    int64_t getOwner(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getOwner), &MantleEntityApi::getOwner)) return 0;
        return api_->getOwner(uniqueId);
    }

    bool setOwner(int64_t uniqueId, int64_t ownerId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setOwner), &MantleEntityApi::setOwner)) return false;
        return api_->setOwner(uniqueId, ownerId);
    }

    bool setLeashHolder(int64_t uniqueId, int64_t holderId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setLeashHolder), &MantleEntityApi::setLeashHolder)) return false;
        return api_->setLeashHolder(uniqueId, holderId);
    }

    int64_t getVehicle(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getVehicle), &MantleEntityApi::getVehicle)) return 0;
        return api_->getVehicle(uniqueId);
    }

    bool setEntityVariant(int64_t uniqueId, int32_t variant) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityVariant), &MantleEntityApi::setEntityVariant)) return false;
        return api_->setEntityVariant(uniqueId, variant);
    }

    bool setEntityColor(int64_t uniqueId, int32_t color) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityColor), &MantleEntityApi::setEntityColor)) return false;
        return api_->setEntityColor(uniqueId, color);
    }

    bool setArmorStandPoseIndex(int64_t uniqueId, int32_t poseIndex) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setArmorStandPoseIndex), &MantleEntityApi::setArmorStandPoseIndex)) return false;
        return api_->setArmorStandPoseIndex(uniqueId, poseIndex);
    }

    bool getItemEntityStack(int64_t itemEntityId, MantleSlotItem* outSlotItem) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getItemEntityStack), &MantleEntityApi::getItemEntityStack)) return false;
        return api_->getItemEntityStack(itemEntityId, outSlotItem);
    }

    bool getEntityBoundingBox(int64_t uniqueId, MantleAABB* outBox) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityBoundingBox), &MantleEntityApi::getEntityBoundingBox)) return false;
        return api_->getEntityBoundingBox(uniqueId, outBox);
    }

    bool getEntityHeadLocation(int64_t uniqueId, double* outX, double* outY, double* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityHeadLocation), &MantleEntityApi::getEntityHeadLocation)) return false;
        return api_->getEntityHeadLocation(uniqueId, outX, outY, outZ);
    }

    bool getViewDirection(int64_t uniqueId, float* outDx, float* outDy, float* outDz) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getViewDirection), &MantleEntityApi::getViewDirection)) return false;
        return api_->getViewDirection(uniqueId, outDx, outDy, outDz);
    }

    bool clearVelocity(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, clearVelocity), &MantleEntityApi::clearVelocity)) return false;
        return api_->clearVelocity(uniqueId);
    }

    bool isEntityInWater(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityInWater), &MantleEntityApi::isEntityInWater)) return false;
        return api_->isEntityInWater(uniqueId);
    }

    bool setFuseTicks(int64_t tntId, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setFuseTicks), &MantleEntityApi::setFuseTicks)) return false;
        return api_->setFuseTicks(tntId, ticks);
    }

    bool setCreeperPowered(int64_t creeperId, bool powered) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setCreeperPowered), &MantleEntityApi::setCreeperPowered)) return false;
        return api_->setCreeperPowered(creeperId, powered);
    }

    bool getEntityHomePos(int64_t uniqueId, int32_t* outX, int32_t* outY, int32_t* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityHomePos), &MantleEntityApi::getEntityHomePos)) return false;
        return api_->getEntityHomePos(uniqueId, outX, outY, outZ);
    }

    bool setEntityHomePos(int64_t uniqueId, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityHomePos), &MantleEntityApi::setEntityHomePos)) return false;
        return api_->setEntityHomePos(uniqueId, x, y, z);
    }

    bool getVillagerJobSite(int64_t villagerId, int32_t* outX, int32_t* outY, int32_t* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getVillagerJobSite), &MantleEntityApi::getVillagerJobSite)) return false;
        return api_->getVillagerJobSite(villagerId, outX, outY, outZ);
    }

    bool setProjectileDamage(int64_t projectileId, float damage) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setProjectileDamage), &MantleEntityApi::setProjectileDamage)) return false;
        return api_->setProjectileDamage(projectileId, damage);
    }

    bool setArrowPierceLevel(int64_t arrowId, int32_t level) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setArrowPierceLevel), &MantleEntityApi::setArrowPierceLevel)) return false;
        return api_->setArrowPierceLevel(arrowId, level);
    }

    bool setProjectileCritical(int64_t projectileId, bool critical) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setProjectileCritical), &MantleEntityApi::setProjectileCritical)) return false;
        return api_->setProjectileCritical(projectileId, critical);
    }

    bool setCreeperIgnited(int64_t creeperId, bool ignited) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setCreeperIgnited), &MantleEntityApi::setCreeperIgnited)) return false;
        return api_->setCreeperIgnited(creeperId, ignited);
    }

    bool explodeCreeperNow(int64_t creeperId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, explodeCreeperNow), &MantleEntityApi::explodeCreeperNow)) return false;
        return api_->explodeCreeperNow(creeperId);
    }

    bool setEndermanCarriedBlock(int64_t endermanId, const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEndermanCarriedBlock), &MantleEntityApi::setEndermanCarriedBlock)) return false;
        return api_->setEndermanCarriedBlock(endermanId, blockId.c_str());
    }

    bool setWolfCollarColor(int64_t wolfId, int32_t color) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setWolfCollarColor), &MantleEntityApi::setWolfCollarColor)) return false;
        return api_->setWolfCollarColor(wolfId, color);
    }

    bool setWolfAngry(int64_t wolfId, bool angry) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setWolfAngry), &MantleEntityApi::setWolfAngry)) return false;
        return api_->setWolfAngry(wolfId, angry);
    }

    bool setShulkerPeek(int64_t shulkerId, float peek) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setShulkerPeek), &MantleEntityApi::setShulkerPeek)) return false;
        return api_->setShulkerPeek(shulkerId, peek);
    }

    bool setBeeAnger(int64_t beeId, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setBeeAnger), &MantleEntityApi::setBeeAnger)) return false;
        return api_->setBeeAnger(beeId, ticks);
    }

    bool isInsideVehicle(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isInsideVehicle), &MantleEntityApi::isInsideVehicle)) return false;
        return api_->isInsideVehicle(uniqueId);
    }

    bool isVehicleEmpty(int64_t vehicleId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isVehicleEmpty), &MantleEntityApi::isVehicleEmpty)) return false;
        return api_->isVehicleEmpty(vehicleId);
    }

    bool setIronGolemPlayerCreated(int64_t golemId, bool playerCreated) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setIronGolemPlayerCreated), &MantleEntityApi::setIronGolemPlayerCreated)) return false;
        return api_->setIronGolemPlayerCreated(golemId, playerCreated);
    }

    bool setSlimeSize(int64_t entityId, int32_t size) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setSlimeSize), &MantleEntityApi::setSlimeSize)) return false;
        return api_->setSlimeSize(entityId, size);
    }

    bool setPhantomSize(int64_t entityId, int32_t size) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setPhantomSize), &MantleEntityApi::setPhantomSize)) return false;
        return api_->setPhantomSize(entityId, size);
    }

    bool setWardenAnger(int64_t wardenId, int64_t targetId, int32_t anger) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setWardenAnger), &MantleEntityApi::setWardenAnger)) return false;
        return api_->setWardenAnger(wardenId, targetId, anger);
    }

    bool setPiglinZombificationImmune(int64_t entityId, bool immune) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setPiglinZombificationImmune), &MantleEntityApi::setPiglinZombificationImmune)) return false;
        return api_->setPiglinZombificationImmune(entityId, immune);
    }

    bool setGuardianElder(int64_t entityId, bool elder) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setGuardianElder), &MantleEntityApi::setGuardianElder)) return false;
        return api_->setGuardianElder(entityId, elder);
    }

    bool setSheared(int64_t entityId, bool sheared) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setSheared), &MantleEntityApi::setSheared)) return false;
        return api_->setSheared(entityId, sheared);
    }

    bool setEntityNoClip(int64_t entityId, bool noClip) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityNoClip), &MantleEntityApi::setEntityNoClip)) return false;
        return api_->setEntityNoClip(entityId, noClip);
    }

    std::string getEntityCategory(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityCategory), &MantleEntityApi::getEntityCategory)) return {};
        return detail::readCStringTwoCall([this, uniqueId](char* buf, size_t cap) { return api_->getEntityCategory(uniqueId, buf, cap); });
    }

    bool setCustomProjectileVelocity(int64_t projectileId, float vx, float vy, float vz) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setCustomProjectileVelocity), &MantleEntityApi::setCustomProjectileVelocity)) return false;
        return api_->setCustomProjectileVelocity(projectileId, vx, vy, vz);
    }

    int64_t getProjectileShooter(int64_t projectileId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getProjectileShooter), &MantleEntityApi::getProjectileShooter)) return 0;
        return api_->getProjectileShooter(projectileId);
    }

    bool isProjectileInGround(int64_t projectileId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isProjectileInGround), &MantleEntityApi::isProjectileInGround)) return false;
        return api_->isProjectileInGround(projectileId);
    }

    std::string getPaintingMotif(int64_t entityId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getPaintingMotif), &MantleEntityApi::getPaintingMotif)) return {};
        return detail::readCStringTwoCall([this, entityId](char* buf, size_t cap) { return api_->getPaintingMotif(entityId, buf, cap); });
    }

    bool setPaintingMotif(int64_t entityId, const std::string& motifName) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setPaintingMotif), &MantleEntityApi::setPaintingMotif)) return false;
        return api_->setPaintingMotif(entityId, motifName.c_str());
    }

    bool setMinecartMaxSpeed(int64_t minecartId, float maxSpeed) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setMinecartMaxSpeed), &MantleEntityApi::setMinecartMaxSpeed)) return false;
        return api_->setMinecartMaxSpeed(minecartId, maxSpeed);
    }

    bool setMinecartDisplayBlock(int64_t minecartId, const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setMinecartDisplayBlock), &MantleEntityApi::setMinecartDisplayBlock)) return false;
        return api_->setMinecartDisplayBlock(minecartId, blockId.c_str());
    }

    bool setArrowPickupStatus(int64_t arrowId, int32_t status) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setArrowPickupStatus), &MantleEntityApi::setArrowPickupStatus)) return false;
        return api_->setArrowPickupStatus(arrowId, status);
    }

    bool restockVillagerTrades(int64_t villagerId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, restockVillagerTrades), &MantleEntityApi::restockVillagerTrades)) return false;
        return api_->restockVillagerTrades(villagerId);
    }

    bool setEndermanScreaming(int64_t entityId, bool screaming) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEndermanScreaming), &MantleEntityApi::setEndermanScreaming)) return false;
        return api_->setEndermanScreaming(entityId, screaming);
    }

    bool setShulkerColor(int64_t shulkerId, int32_t color) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setShulkerColor), &MantleEntityApi::setShulkerColor)) return false;
        return api_->setShulkerColor(shulkerId, color);
    }

    bool setTropicalFishVariant(int64_t fishId, int32_t variant) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setTropicalFishVariant), &MantleEntityApi::setTropicalFishVariant)) return false;
        return api_->setTropicalFishVariant(fishId, variant);
    }

    bool setHorseStyle(int64_t horseId, int32_t style) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setHorseStyle), &MantleEntityApi::setHorseStyle)) return false;
        return api_->setHorseStyle(horseId, style);
    }

    int32_t getEntityTicksLived(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityTicksLived), &MantleEntityApi::getEntityTicksLived)) return 0;
        return api_->getEntityTicksLived(uniqueId);
    }

    bool setEntityTicksLived(int64_t uniqueId, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityTicksLived), &MantleEntityApi::setEntityTicksLived)) return false;
        return api_->setEntityTicksLived(uniqueId, ticks);
    }

    bool isEntityPersistent(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityPersistent), &MantleEntityApi::isEntityPersistent)) return false;
        return api_->isEntityPersistent(uniqueId);
    }

    bool setMobAware(int64_t uniqueId, bool aware) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setMobAware), &MantleEntityApi::setMobAware)) return false;
        return api_->setMobAware(uniqueId, aware);
    }

    bool setAllayDancing(int64_t allayId, bool dancing) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setAllayDancing), &MantleEntityApi::setAllayDancing)) return false;
        return api_->setAllayDancing(allayId, dancing);
    }

    bool setSnifferState(int64_t snifferId, int32_t state) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setSnifferState), &MantleEntityApi::setSnifferState)) return false;
        return api_->setSnifferState(snifferId, state);
    }

    bool setArmadilloState(int64_t armadilloId, int32_t state) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setArmadilloState), &MantleEntityApi::setArmadilloState)) return false;
        return api_->setArmadilloState(armadilloId, state);
    }

    bool setCamelDashing(int64_t camelId, bool dashing) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setCamelDashing), &MantleEntityApi::setCamelDashing)) return false;
        return api_->setCamelDashing(camelId, dashing);
    }

    int32_t getEntityAirSupply(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityAirSupply), &MantleEntityApi::getEntityAirSupply)) return 0;
        return api_->getEntityAirSupply(uniqueId);
    }

    bool setEntityMaxAirSupply(int64_t uniqueId, int32_t maxTicks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityMaxAirSupply), &MantleEntityApi::setEntityMaxAirSupply)) return false;
        return api_->setEntityMaxAirSupply(uniqueId, maxTicks);
    }

    bool setGuardianLaserTarget(int64_t guardianId, int64_t targetId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setGuardianLaserTarget), &MantleEntityApi::setGuardianLaserTarget)) return false;
        return api_->setGuardianLaserTarget(guardianId, targetId);
    }

    bool setVexLifeTicks(int64_t vexId, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setVexLifeTicks), &MantleEntityApi::setVexLifeTicks)) return false;
        return api_->setVexLifeTicks(vexId, ticks);
    }

    bool setGoatScreaming(int64_t goatId, bool screaming) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setGoatScreaming), &MantleEntityApi::setGoatScreaming)) return false;
        return api_->setGoatScreaming(goatId, screaming);
    }

    bool setGoatHorns(int64_t goatId, bool leftHorn, bool rightHorn) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setGoatHorns), &MantleEntityApi::setGoatHorns)) return false;
        return api_->setGoatHorns(goatId, leftHorn, rightHorn);
    }

    bool setBeeNectar(int64_t beeId, bool hasNectar) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setBeeNectar), &MantleEntityApi::setBeeNectar)) return false;
        return api_->setBeeNectar(beeId, hasNectar);
    }

    bool setBeeStung(int64_t beeId, bool hasStung) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setBeeStung), &MantleEntityApi::setBeeStung)) return false;
        return api_->setBeeStung(beeId, hasStung);
    }

    bool setEntityFireImmune(int64_t uniqueId, bool immune) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityFireImmune), &MantleEntityApi::setEntityFireImmune)) return false;
        return api_->setEntityFireImmune(uniqueId, immune);
    }

    bool isEntityFireImmune(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityFireImmune), &MantleEntityApi::isEntityFireImmune)) return false;
        return api_->isEntityFireImmune(uniqueId);
    }

    bool setEndCrystalShowBase(int64_t crystalId, bool showBase) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEndCrystalShowBase), &MantleEntityApi::setEndCrystalShowBase)) return false;
        return api_->setEndCrystalShowBase(crystalId, showBase);
    }

    bool setEndCrystalBeamTarget(int64_t crystalId, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEndCrystalBeamTarget), &MantleEntityApi::setEndCrystalBeamTarget)) return false;
        return api_->setEndCrystalBeamTarget(crystalId, x, y, z);
    }

    bool setFallingBlockDropItem(int64_t fallingId, bool dropItem) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setFallingBlockDropItem), &MantleEntityApi::setFallingBlockDropItem)) return false;
        return api_->setFallingBlockDropItem(fallingId, dropItem);
    }

    int32_t getEntityVariant(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityVariant), &MantleEntityApi::getEntityVariant)) return 0;
        return api_->getEntityVariant(uniqueId);
    }

    int32_t getEntityColor(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityColor), &MantleEntityApi::getEntityColor)) return 0;
        return api_->getEntityColor(uniqueId);
    }

    bool addEntityVelocity(int64_t uniqueId, float dvx, float dvy, float dvz) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, addEntityVelocity), &MantleEntityApi::addEntityVelocity)) return false;
        return api_->addEntityVelocity(uniqueId, dvx, dvy, dvz);
    }

    bool detonateFirework(int64_t fireworkId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, detonateFirework), &MantleEntityApi::detonateFirework)) return false;
        return api_->detonateFirework(fireworkId);
    }

    bool setFireworkShotAtAngle(int64_t fireworkId, bool shotAtAngle) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setFireworkShotAtAngle), &MantleEntityApi::setFireworkShotAtAngle)) return false;
        return api_->setFireworkShotAtAngle(fireworkId, shotAtAngle);
    }

    bool setArrowKnockbackStrength(int64_t arrowId, int32_t level) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setArrowKnockbackStrength), &MantleEntityApi::setArrowKnockbackStrength)) return false;
        return api_->setArrowKnockbackStrength(arrowId, level);
    }

    bool setWitherInvulTicks(int64_t witherId, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setWitherInvulTicks), &MantleEntityApi::setWitherInvulTicks)) return false;
        return api_->setWitherInvulTicks(witherId, ticks);
    }

    size_t getEntityPassengersRecursive(int64_t uniqueId, int64_t* outIds, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityPassengersRecursive), &MantleEntityApi::getEntityPassengersRecursive)) return 0;
        return api_->getEntityPassengersRecursive(uniqueId, outIds, maxCount);
    }

    std::string getEntityFacing(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityFacing), &MantleEntityApi::getEntityFacing)) return {};
        return detail::readCStringTwoCall([this, uniqueId](char* buf, size_t cap) { return api_->getEntityFacing(uniqueId, buf, cap); });
    }

    bool teleportWithVelocity(int64_t uniqueId, const std::string& dimension, double x, double y, double z, float vx, float vy, float vz) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, teleportWithVelocity), &MantleEntityApi::teleportWithVelocity)) return false;
        return api_->teleportWithVelocity(uniqueId, dimension.c_str(), x, y, z, vx, vy, vz);
    }

    bool setMobTargetPlayer(int64_t mobId, const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setMobTargetPlayer), &MantleEntityApi::setMobTargetPlayer)) return false;
        return api_->setMobTargetPlayer(mobId, playerName.c_str());
    }

    bool setThrownPotionEffect(int64_t potionId, const std::string& effectId, int32_t durationTicks, int32_t amplifier) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setThrownPotionEffect), &MantleEntityApi::setThrownPotionEffect)) return false;
        return api_->setThrownPotionEffect(potionId, effectId.c_str(), durationTicks, amplifier);
    }

    bool setZombieVillagerConversionTime(int64_t entityId, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setZombieVillagerConversionTime), &MantleEntityApi::setZombieVillagerConversionTime)) return false;
        return api_->setZombieVillagerConversionTime(entityId, ticks);
    }

    bool setCreeperExplosionRadius(int64_t creeperId, float radius) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setCreeperExplosionRadius), &MantleEntityApi::setCreeperExplosionRadius)) return false;
        return api_->setCreeperExplosionRadius(creeperId, radius);
    }

    bool setEntityHitboxSize(int64_t entityId, float width, float height) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityHitboxSize), &MantleEntityApi::setEntityHitboxSize)) return false;
        return api_->setEntityHitboxSize(entityId, width, height);
    }

    bool getEntityHitboxSize(int64_t entityId, float* outWidth, float* outHeight) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityHitboxSize), &MantleEntityApi::getEntityHitboxSize)) return false;
        return api_->getEntityHitboxSize(entityId, outWidth, outHeight);
    }

    bool isEntityLookingAt(int64_t entityId, double x, double y, double z, float maxAngleDeg) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityLookingAt), &MantleEntityApi::isEntityLookingAt)) return false;
        return api_->isEntityLookingAt(entityId, x, y, z, maxAngleDeg);
    }

    double getEntityDistanceSq(int64_t entityIdA, int64_t entityIdB) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityDistanceSq), &MantleEntityApi::getEntityDistanceSq)) return 0;
        return api_->getEntityDistanceSq(entityIdA, entityIdB);
    }

    bool setVillagerWillingToBreed(int64_t villagerId, bool willing) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setVillagerWillingToBreed), &MantleEntityApi::setVillagerWillingToBreed)) return false;
        return api_->setVillagerWillingToBreed(villagerId, willing);
    }

    bool setTntSourceEntity(int64_t tntId, int64_t sourceEntityId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setTntSourceEntity), &MantleEntityApi::setTntSourceEntity)) return false;
        return api_->setTntSourceEntity(tntId, sourceEntityId);
    }

    bool setEndermanTeleportDisabled(int64_t endermanId, bool disabled) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEndermanTeleportDisabled), &MantleEntityApi::setEndermanTeleportDisabled)) return false;
        return api_->setEndermanTeleportDisabled(endermanId, disabled);
    }

    float getAttributeBase(int64_t uniqueId, const std::string& attrName) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getAttributeBase), &MantleEntityApi::getAttributeBase)) return 0;
        return api_->getAttributeBase(uniqueId, attrName.c_str());
    }

    bool resetAttribute(int64_t uniqueId, const std::string& attrName) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, resetAttribute), &MantleEntityApi::resetAttribute)) return false;
        return api_->resetAttribute(uniqueId, attrName.c_str());
    }

    double getEntitySpeed(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntitySpeed), &MantleEntityApi::getEntitySpeed)) return 0;
        return api_->getEntitySpeed(uniqueId);
    }
