    explicit EntityManager(const MantleEntityApi* api = nullptr) : api_(api) {}

    int64_t spawn(const std::string& dimension, const std::string& entityTypeId,
                  double x, double y, double z, const std::string& nameTag = "") const {
        if (!api_ || !api_->spawn) return 0;
        return api_->spawn(dimension.c_str(), entityTypeId.c_str(), x, y, z,
                           nameTag.empty() ? nullptr : nameTag.c_str());
    }

    bool remove(int64_t uniqueId) const {
        return remove(std::to_string(uniqueId));
    }

    bool remove(const std::string& entityId) const {
        return api_ && api_->remove && api_->remove(entityId.c_str());
    }

    bool setNameTag(int64_t uniqueId, const std::string& nameTag) const {
        return setNameTag(std::to_string(uniqueId), nameTag);
    }

    bool setNameTag(const std::string& entityId, const std::string& nameTag) const {
        return api_ && api_->setNameTag && api_->setNameTag(entityId.c_str(), nameTag.c_str());
    }

    bool teleport(int64_t uniqueId, const std::string& dimension, double x, double y, double z) const {
        return teleport(std::to_string(uniqueId), dimension, x, y, z);
    }

    bool teleport(const std::string& entityId, const std::string& dimension, double x, double y, double z) const {
        return api_ && api_->teleport && api_->teleport(entityId.c_str(), dimension.c_str(), x, y, z);
    }

    std::vector<MantleEntitySnapshot> queryInRadius(const std::string& dimension, double x, double y, double z,
                                                    double radius, size_t maxCount = 128) const {
        std::vector<MantleEntitySnapshot> out;
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, queryInRadiusSync), &MantleEntityApi::queryInRadiusSync) ||
            maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->queryInRadiusSync(dimension.c_str(), x, y, z, radius, out.data(), out.size());
        out.resize(n);
        return out;
    }

    bool queryInRadiusAsync(const std::string& dimension, double x, double y, double z, double radius,
                            std::function<void(const std::string& entitiesJson)> cb) const {
        if (!api_ || !api_->queryInRadius || !cb) return false;
        auto* heapFn = new detail::EntitiesQueryCallbackFn(std::move(cb));
        if (!api_->queryInRadius(dimension.c_str(), x, y, z, radius, &detail::entitiesQueryTrampoline, heapFn,
                                 &detail::destroyHeapCallback<detail::EntitiesQueryCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    std::optional<MantleEntitySnapshot> getState(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityState), &MantleEntityApi::getEntityState)) return std::nullopt;
        MantleEntitySnapshot snap{};
        if (!api_->getEntityState(uniqueId, &snap)) return std::nullopt;
        return snap;
    }

    bool isValid(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityValid), &MantleEntityApi::isEntityValid)) return false;
        return api_->isEntityValid(uniqueId);
    }

    bool isAlive(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityAlive), &MantleEntityApi::isEntityAlive)) return false;
        return api_->isEntityAlive(uniqueId);
    }

    std::optional<float> getAttribute(int64_t uniqueId, const std::string& attributeName) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getAttribute), &MantleEntityApi::getAttribute)) return std::nullopt;
        float val = 0.0f;
        if (!api_->getAttribute(uniqueId, attributeName.c_str(), &val)) return std::nullopt;
        return val;
    }

    bool setAttribute(int64_t uniqueId, const std::string& attributeName, float value) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setAttribute), &MantleEntityApi::setAttribute)) return false;
        return api_->setAttribute(uniqueId, attributeName.c_str(), value);
    }

    bool setHealth(int64_t uniqueId, float health) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityHealth), &MantleEntityApi::setEntityHealth)) return false;
        return api_->setEntityHealth(uniqueId, health);
    }

    bool setMaxHealth(int64_t uniqueId, float maxHealth) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityMaxHealth), &MantleEntityApi::setEntityMaxHealth)) return false;
        return api_->setEntityMaxHealth(uniqueId, maxHealth);
    }

    bool damage(int64_t uniqueId, float amount, const std::string& cause = "entity_attack",
                int64_t attackerUniqueId = 0) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, damageEntity), &MantleEntityApi::damageEntity)) return false;
        return api_->damageEntity(uniqueId, amount, cause.c_str(), attackerUniqueId);
    }

    bool setAI(int64_t uniqueId, bool enabled) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setAI), &MantleEntityApi::setAI)) return false;
        return api_->setAI(uniqueId, enabled);
    }

    bool hasAI(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, hasAI), &MantleEntityApi::hasAI)) return false;
        return api_->hasAI(uniqueId);
    }

    bool setGravity(int64_t uniqueId, bool enabled) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setGravity), &MantleEntityApi::setGravity)) return false;
        return api_->setGravity(uniqueId, enabled);
    }

    bool setSilent(int64_t uniqueId, bool silent) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setSilent), &MantleEntityApi::setSilent)) return false;
        return api_->setSilent(uniqueId, silent);
    }

    bool setVelocity(int64_t uniqueId, float vx, float vy, float vz) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setVelocity), &MantleEntityApi::setVelocity)) return false;
        return api_->setVelocity(uniqueId, vx, vy, vz);
    }

    std::optional<Vec3f> getVelocity(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getVelocity), &MantleEntityApi::getVelocity)) return std::nullopt;
        Vec3f v{};
        if (!api_->getVelocity(uniqueId, &v.x, &v.y, &v.z)) return std::nullopt;
        return v;
    }

    bool applyImpulse(int64_t uniqueId, float vx, float vy, float vz) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, applyImpulse), &MantleEntityApi::applyImpulse)) return false;
        return api_->applyImpulse(uniqueId, vx, vy, vz);
    }

    bool lookAt(int64_t uniqueId, double x, double y, double z) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, lookAt), &MantleEntityApi::lookAt)) return false;
        return api_->lookAt(uniqueId, x, y, z);
    }

    bool setPersistent(int64_t uniqueId, bool persistent) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setPersistent), &MantleEntityApi::setPersistent)) return false;
        return api_->setPersistent(uniqueId, persistent);
    }

    bool setInvulnerable(int64_t uniqueId, bool invulnerable) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setInvulnerable), &MantleEntityApi::setInvulnerable)) return false;
        return api_->setInvulnerable(uniqueId, invulnerable);
    }

    bool setInvisible(int64_t uniqueId, bool invisible) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setInvisible), &MantleEntityApi::setInvisible)) return false;
        return api_->setInvisible(uniqueId, invisible);
    }

    bool setScale(int64_t uniqueId, float scale) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityScale), &MantleEntityApi::setEntityScale)) return false;
        return api_->setEntityScale(uniqueId, scale);
    }

    bool addEffect(int64_t uniqueId, const std::string& effectId, int32_t durationSec,
                   int32_t amplifier = 0, bool showParticles = true) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, addEntityEffect), &MantleEntityApi::addEntityEffect)) return false;
        return api_->addEntityEffect(uniqueId, effectId.c_str(), durationSec, amplifier, showParticles);
    }

    bool removeEffect(int64_t uniqueId, const std::string& effectId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, removeEntityEffect), &MantleEntityApi::removeEntityEffect)) return false;
        return api_->removeEntityEffect(uniqueId, effectId.c_str());
    }

    bool clearEffects(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, clearEntityEffects), &MantleEntityApi::clearEntityEffects)) return false;
        return api_->clearEntityEffects(uniqueId);
    }

    std::vector<MantleEffectInfo> getEffects(int64_t uniqueId, size_t maxCount = 32) const {
        std::vector<MantleEffectInfo> out;
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityEffects), &MantleEntityApi::getEntityEffects) ||
            maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getEntityEffects(uniqueId, out.data(), out.size());
        out.resize(n);
        return out;
    }

    bool setEquipment(int64_t uniqueId, MantleEquipmentSlot slot, const MantleItemStack* item) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityEquipment), &MantleEntityApi::setEntityEquipment)) return false;
        return api_->setEntityEquipment(uniqueId, slot, item);
    }

    bool setEquipment(int64_t uniqueId, MantleEquipmentSlot slot, const ItemStackBuilder& builder) const {
        return builder.withRaw([this, uniqueId, slot](const MantleItemStack& st) {
            return setEquipment(uniqueId, slot, &st);
        });
    }

    std::optional<MantleSlotItem> getEquipment(int64_t uniqueId, MantleEquipmentSlot slot) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityEquipment), &MantleEntityApi::getEntityEquipment)) return std::nullopt;
        MantleSlotItem item{};
        item.structSize = sizeof(MantleSlotItem);
        if (!api_->getEntityEquipment(uniqueId, slot, &item)) return std::nullopt;
        return item;
    }

    bool addTag(int64_t uniqueId, const std::string& tag) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, addScoreboardTag), &MantleEntityApi::addScoreboardTag)) return false;
        return api_->addScoreboardTag(uniqueId, tag.c_str());
    }

    bool removeTag(int64_t uniqueId, const std::string& tag) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, removeScoreboardTag), &MantleEntityApi::removeScoreboardTag)) return false;
        return api_->removeScoreboardTag(uniqueId, tag.c_str());
    }

    bool hasTag(int64_t uniqueId, const std::string& tag) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, hasScoreboardTag), &MantleEntityApi::hasScoreboardTag)) return false;
        return api_->hasScoreboardTag(uniqueId, tag.c_str());
    }

    std::vector<int64_t> getPassengers(int64_t uniqueId, size_t maxCount = 16) const {
        std::vector<int64_t> out;
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getPassengers), &MantleEntityApi::getPassengers) ||
            maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getPassengers(uniqueId, out.data(), out.size());
        out.resize(n);
        return out;
    }

    bool triggerEvent(int64_t uniqueId, const std::string& eventName) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, triggerEntityEvent), &MantleEntityApi::triggerEntityEvent)) return false;
        return api_->triggerEntityEvent(uniqueId, eventName.c_str());
    }

    bool playAnimation(int64_t uniqueId, const std::string& animation,
                       const std::string& controller = "", float blendOutTime = 0.0f) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, playAnimation), &MantleEntityApi::playAnimation)) return false;
        return api_->playAnimation(uniqueId, animation.c_str(),
                                   controller.empty() ? nullptr : controller.c_str(), blendOutTime);
    }

    int64_t launchProjectile(int64_t shooterId, const std::string& projectileTypeId,
                             float vx, float vy, float vz) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, launchProjectile), &MantleEntityApi::launchProjectile)) return 0;
        return api_->launchProjectile(shooterId, projectileTypeId.c_str(), vx, vy, vz);
    }

    std::optional<std::string> getNbt(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityNbt), &MantleEntityApi::getEntityNbt)) {
            return std::nullopt;
        }
        std::string out = detail::readCStringFixed(8192, [this, uniqueId](char* buf, size_t cap) {
            return api_->getEntityNbt(uniqueId, buf, cap);
        });
        if (out.empty()) return std::nullopt;
        return out;
    }

    bool setNbt(int64_t uniqueId, const std::string& nbtBase64) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityNbt), &MantleEntityApi::setEntityNbt)) return false;
        return api_->setEntityNbt(uniqueId, nbtBase64.c_str());
    }

    int64_t spawnFloatingText(const std::string& dimension, double x, double y, double z,
                              const std::string& text, const std::string& viewerOrEmpty = "") const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, spawnFloatingText), &MantleEntityApi::spawnFloatingText)) return 0;
        return api_->spawnFloatingText(viewerOrEmpty.empty() ? nullptr : viewerOrEmpty.c_str(),
                                       dimension.c_str(), x, y, z, text.c_str());
    }

    bool updateFloatingText(int64_t holoId, const std::string& text) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, updateFloatingText), &MantleEntityApi::updateFloatingText)) return false;
        return api_->updateFloatingText(holoId, text.c_str());
    }

    bool removeFloatingText(int64_t holoId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, removeFloatingText), &MantleEntityApi::removeFloatingText)) return false;
        return api_->removeFloatingText(holoId);
    }

    bool setFireTicks(int64_t uniqueId, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setFireTicks), &MantleEntityApi::setFireTicks)) return false;
        return api_->setFireTicks(uniqueId, ticks);
    }

    bool addPassenger(int64_t vehicleUniqueId, int64_t passengerUniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, addPassenger), &MantleEntityApi::addPassenger)) return false;
        return api_->addPassenger(vehicleUniqueId, passengerUniqueId);
    }

    bool ejectPassengers(int64_t vehicleUniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, ejectPassengers), &MantleEntityApi::ejectPassengers)) return false;
        return api_->ejectPassengers(vehicleUniqueId);
    }

    bool hasEntityEffect(int64_t uniqueId, const std::string& effectId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, hasEntityEffect), &MantleEntityApi::hasEntityEffect)) return false;
        return api_->hasEntityEffect(uniqueId, effectId.c_str());
    }

    bool setEntityRotation(int64_t uniqueId, float yaw, float pitch) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityRotation), &MantleEntityApi::setEntityRotation)) return false;
        return api_->setEntityRotation(uniqueId, yaw, pitch);
    }

    bool getEntityRotation(int64_t uniqueId, float* outYaw, float* outPitch) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityRotation), &MantleEntityApi::getEntityRotation)) return false;
        return api_->getEntityRotation(uniqueId, outYaw, outPitch);
    }

    bool isInvisible(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isInvisible), &MantleEntityApi::isInvisible)) return false;
        return api_->isInvisible(uniqueId);
    }

    bool setCustomNameVisible(int64_t uniqueId, bool visible) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setCustomNameVisible), &MantleEntityApi::setCustomNameVisible)) return false;
        return api_->setCustomNameVisible(uniqueId, visible);
    }

    int64_t getMobTarget(int64_t mobUniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getMobTarget), &MantleEntityApi::getMobTarget)) return 0;
        return api_->getMobTarget(mobUniqueId);
    }

    bool setMobTarget(int64_t mobUniqueId, int64_t targetUniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setMobTarget), &MantleEntityApi::setMobTarget)) return false;
        return api_->setMobTarget(mobUniqueId, targetUniqueId);
    }

    bool setCollidable(int64_t uniqueId, bool collidable) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setCollidable), &MantleEntityApi::setCollidable)) return false;
        return api_->setCollidable(uniqueId, collidable);
    }

    MantleSpawnReason getEntitySpawnReason(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntitySpawnReason), &MantleEntityApi::getEntitySpawnReason)) return static_cast<MantleSpawnReason>(0);
        return api_->getEntitySpawnReason(uniqueId);
    }

    bool moveEntityTo(int64_t mobId, double x, double y, double z, float speed) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, moveEntityTo), &MantleEntityApi::moveEntityTo)) return false;
        return api_->moveEntityTo(mobId, x, y, z, speed);
    }

    bool hasLineOfSight(int64_t entityId, int64_t targetId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, hasLineOfSight), &MantleEntityApi::hasLineOfSight)) return false;
        return api_->hasLineOfSight(entityId, targetId);
    }

    bool setItemPickupDelay(int64_t itemEntityId, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setItemPickupDelay), &MantleEntityApi::setItemPickupDelay)) return false;
        return api_->setItemPickupDelay(itemEntityId, ticks);
    }

    bool setItemOwner(int64_t itemEntityId, const std::string& xuid) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setItemOwner), &MantleEntityApi::setItemOwner)) return false;
        return api_->setItemOwner(itemEntityId, xuid.c_str());
    }

    bool setVillagerProfession(int64_t entityId, int32_t profession) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setVillagerProfession), &MantleEntityApi::setVillagerProfession)) return false;
        return api_->setVillagerProfession(entityId, profession);
    }

    bool setVillagerLevel(int64_t entityId, int32_t level) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setVillagerLevel), &MantleEntityApi::setVillagerLevel)) return false;
        return api_->setVillagerLevel(entityId, level);
    }

    bool setVillagerExperience(int64_t entityId, int32_t xp) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setVillagerExperience), &MantleEntityApi::setVillagerExperience)) return false;
        return api_->setVillagerExperience(entityId, xp);
    }

    bool setVillagerBiomeType(int64_t entityId, int32_t biomeType) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setVillagerBiomeType), &MantleEntityApi::setVillagerBiomeType)) return false;
        return api_->setVillagerBiomeType(entityId, biomeType);
    }

    bool isSilent(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isSilent), &MantleEntityApi::isSilent)) return false;
        return api_->isSilent(uniqueId);
    }

    float getEntityMaxHealth(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityMaxHealth), &MantleEntityApi::getEntityMaxHealth)) return 0;
        return api_->getEntityMaxHealth(uniqueId);
    }

    int32_t getEntityAge(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityAge), &MantleEntityApi::getEntityAge)) return 0;
        return api_->getEntityAge(uniqueId);
    }

    bool setEntityAge(int64_t uniqueId, int32_t ageTicks) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityAge), &MantleEntityApi::setEntityAge)) return false;
        return api_->setEntityAge(uniqueId, ageTicks);
    }

    size_t getNearbyEntitiesBox(int64_t entityId, double rx, double ry, double rz, MantleEntitySnapshot* outArray, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getNearbyEntitiesBox), &MantleEntityApi::getNearbyEntitiesBox)) return 0;
        return api_->getNearbyEntitiesBox(entityId, rx, ry, rz, outArray, maxCount);
    }

    bool ejectVehicle(int64_t passengerUniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, ejectVehicle), &MantleEntityApi::ejectVehicle)) return false;
        return api_->ejectVehicle(passengerUniqueId);
    }

    bool isEntityDead(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityDead), &MantleEntityApi::isEntityDead)) return false;
        return api_->isEntityDead(uniqueId);
    }

    bool isEntityOnGround(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityOnGround), &MantleEntityApi::isEntityOnGround)) return false;
        return api_->isEntityOnGround(uniqueId);
    }

    bool setArmorStandFlags(int64_t entityId, bool isSmall, bool showArms, bool isMarker, bool noBasePlate) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setArmorStandFlags), &MantleEntityApi::setArmorStandFlags)) return false;
        return api_->setArmorStandFlags(entityId, isSmall, showArms, isMarker, noBasePlate);
    }

    bool getEntityGravity(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityGravity), &MantleEntityApi::getEntityGravity)) return false;
        return api_->getEntityGravity(uniqueId);
    }

    bool isEntitySwimming(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntitySwimming), &MantleEntityApi::isEntitySwimming)) return false;
        return api_->isEntitySwimming(uniqueId);
    }

    bool isEntityGliding(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityGliding), &MantleEntityApi::isEntityGliding)) return false;
        return api_->isEntityGliding(uniqueId);
    }

    bool isEntityInLava(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityInLava), &MantleEntityApi::isEntityInLava)) return false;
        return api_->isEntityInLava(uniqueId);
    }

    bool setSitting(int64_t entityId, bool sitting) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setSitting), &MantleEntityApi::setSitting)) return false;
        return api_->setSitting(entityId, sitting);
    }

    bool setTamed(int64_t entityId, bool tamed) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setTamed), &MantleEntityApi::setTamed)) return false;
        return api_->setTamed(entityId, tamed);
    }

    bool setSaddled(int64_t entityId, bool saddled) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setSaddled), &MantleEntityApi::setSaddled)) return false;
        return api_->setSaddled(entityId, saddled);
    }

    size_t getEntityEquipmentAll(int64_t uniqueId, MantleSlotItem* out6) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getEntityEquipmentAll), &MantleEntityApi::getEntityEquipmentAll)) return 0;
        return api_->getEntityEquipmentAll(uniqueId, out6);
    }

    bool setEntityEquipmentAll(int64_t uniqueId, const MantleItemStack* items6) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityEquipmentAll), &MantleEntityApi::setEntityEquipmentAll)) return false;
        return api_->setEntityEquipmentAll(uniqueId, items6);
    }

    bool setMobFollowRange(int64_t uniqueId, float range) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setMobFollowRange), &MantleEntityApi::setMobFollowRange)) return false;
        return api_->setMobFollowRange(uniqueId, range);
    }

    bool setEntityAttackDamage(int64_t uniqueId, float damage) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityAttackDamage), &MantleEntityApi::setEntityAttackDamage)) return false;
        return api_->setEntityAttackDamage(uniqueId, damage);
    }

    bool setEntityArmor(int64_t uniqueId, float armor) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityArmor), &MantleEntityApi::setEntityArmor)) return false;
        return api_->setEntityArmor(uniqueId, armor);
    }

    bool setEntityKnockbackRes(int64_t uniqueId, float resistance) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setEntityKnockbackRes), &MantleEntityApi::setEntityKnockbackRes)) return false;
        return api_->setEntityKnockbackRes(uniqueId, resistance);
    }

    bool setArmorStandLockedSlots(int64_t entityId, uint32_t slotMask) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setArmorStandLockedSlots), &MantleEntityApi::setArmorStandLockedSlots)) return false;
        return api_->setArmorStandLockedSlots(entityId, slotMask);
    }

    bool setBaby(int64_t uniqueId, bool baby) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setBaby), &MantleEntityApi::setBaby)) return false;
        return api_->setBaby(uniqueId, baby);
    }
