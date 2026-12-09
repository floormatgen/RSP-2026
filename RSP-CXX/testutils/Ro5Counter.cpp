#include "rsp/testutils/Ro5Counter.hpp"

#include <print>
#include <utility>

using namespace rsp::testutils;

// MARK: - Proxy

Ro5Counter::Proxy::Proxy(Ro5Counter *owner, bool shouldLog) noexcept:
  _owner (owner),
  _shouldLog (shouldLog)
{}

Ro5Counter::Proxy::Proxy(const Proxy& other) noexcept:
  _owner (other._owner),
  _shouldLog (other._shouldLog)
{
  _owner->_copyConstructorCount += 1;
  if (_shouldLog) { std::println("Copy constructor called"); }
}

Ro5Counter::Proxy::Proxy(Proxy&& other) noexcept:
  _owner (std::move(other._owner)),
  _shouldLog (std::move(other._shouldLog))
{
  _owner->_moveConstructorCount += 1;
  if (_shouldLog) { std::println("Move constructor called"); }
}

Ro5Counter::Proxy& Ro5Counter::Proxy::operator =(const Ro5Counter::Proxy& other) noexcept {
  
  if (this == &other) {
    _owner->_copyAssignmentSelfCount += 1;
    if (_shouldLog) { std::println("Copy assignment on self"); }
    return *this;
  }
  
  _owner->_copyAssignmentDestroyCount += 1;
  other._owner->_copyAssignmentReplaceCount += 1;
  
  if (_shouldLog || other._shouldLog) {
    std::println("Copy assignment operator called");
  }
  
  _owner = other._owner;
  _shouldLog = other._shouldLog;
  
  return *this;
}

Ro5Counter::Proxy& Ro5Counter::Proxy::operator =(Ro5Counter::Proxy&& other) noexcept {
  
  if (this == &other) {
    _owner->_moveAssignmentSelfCount += 1;
    if (_shouldLog) { std::println("Move assignment on self"); }
    return *this;
  }
  
  _owner->_moveAssignmentDestroyCount += 1;
  other._owner->_moveAssignmentReplaceCount += 1;
  
  if (_shouldLog || other._shouldLog) {
    std::println("Move assignment operator called");
  }
  
  _owner = std::move(other._owner);
  _shouldLog = std::move(other._shouldLog);
  
  return *this;
}

Ro5Counter::Proxy::~Proxy() noexcept {
  _owner->_destructorCount += 1;
  if (_shouldLog) { std::println("Destructor called"); }
}

// MARK: - Create Proxy

Ro5Counter::Proxy Ro5Counter::createProxy(bool shouldLog) noexcept {
  return Ro5Counter::Proxy(this, shouldLog);
}

// MARK: - Getters

int Ro5Counter::copyConstructorCount() const noexcept {
  return _copyConstructorCount;
}

int Ro5Counter::moveConstructorCount() const noexcept {
  return _moveConstructorCount;
}

int Ro5Counter::copyAssignmentDestroyCount() const noexcept {
  return _copyAssignmentDestroyCount;
}

int Ro5Counter::copyAssignmentReplaceCount() const noexcept {
  return _copyAssignmentReplaceCount;
}

int Ro5Counter::copyAssignmentSelfCount() const noexcept {
  return _copyAssignmentSelfCount;
}

int Ro5Counter::moveAssignmentDestroyCount() const noexcept {
  return _moveAssignmentDestroyCount;
}

int Ro5Counter::moveAssignmentReplaceCount() const noexcept {
  return _moveAssignmentReplaceCount;
}

int Ro5Counter::moveAssignmentSelfCount() const noexcept {
  return _moveAssignmentSelfCount;
}

int Ro5Counter::destructorCount() const noexcept {
  return _destructorCount;
}

Ro5Counter::Values Ro5Counter::currentValues() const noexcept {
  return {
    .copyConstructorCount         = _copyConstructorCount,
    .moveConstructorCount         = _moveConstructorCount,
    .copyAssignmentDestroyCount   = _copyAssignmentDestroyCount,
    .copyAssignmentReplaceCount   = _copyAssignmentReplaceCount,
    .copyAssignmentSelfCount      = _copyAssignmentSelfCount,
    .moveAssignmentDestroyCount   = _moveAssignmentDestroyCount,
    .moveAssignmentReplaceCount   = _moveAssignmentReplaceCount,
    .moveAssignmentSelfCount      = _moveAssignmentSelfCount,
    .destructorCount              = _destructorCount,
  };
}
