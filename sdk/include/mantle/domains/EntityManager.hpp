#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class EntityManager {
public:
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

    bool isEntityMoving(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityMoving), &MantleEntityApi::isEntityMoving)) return false;
        return api_->isEntityMoving(uniqueId);
    }

    const MantleEntityApi* raw() const { return api_; }
    const MantleEntityApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleEntityApi* api_ = nullptr;
};

} // namespace mantle::sdk
