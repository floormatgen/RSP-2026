#ifndef RSP_TESTUTILS_RO5COUNTER_HPP
#define RSP_TESTUTILS_RO5COUNTER_HPP

namespace rsp::testutils {

class Ro5Counter {
  int _copyConstructorCount = 0;
  int _moveConstructorCount = 0;
  
  int _copyAssignmentDestroyCount = 0;
  int _copyAssignmentReplaceCount = 0;
  int _copyAssignmentSelfCount    = 0;
  
  int _moveAssignmentDestroyCount = 0;
  int _moveAssignmentReplaceCount = 0;
  int _moveAssignmentSelfCount    = 0;
  
  int _destructorCount = 0;
  
public:
  
  class Proxy {
    Ro5Counter *_owner;
    bool _shouldLog;
    
    Proxy(Ro5Counter *owner, bool shouldLog) noexcept;
    
    friend Ro5Counter;
  
  public:
    Proxy(const Proxy& other) noexcept;
    Proxy(Proxy&& other) noexcept;
    Proxy& operator =(const Proxy& other) noexcept;
    Proxy& operator =(Proxy&& other) noexcept;
    ~Proxy() noexcept;
  };
  
  struct Values {
    int copyConstructorCount       = 0;
    int moveConstructorCount       = 0;
    int copyAssignmentDestroyCount = 0;
    int copyAssignmentReplaceCount = 0;
    int copyAssignmentSelfCount    = 0;
    int moveAssignmentDestroyCount = 0;
    int moveAssignmentReplaceCount = 0;
    int moveAssignmentSelfCount    = 0;
    int destructorCount            = 0;
    
    bool operator ==(const Values&) const noexcept = default;
  };
  
  Proxy createProxy(bool shouldLog = false) noexcept;
  
  int copyConstructorCount() const noexcept;
  int moveConstructorCount() const noexcept;
  
  int copyAssignmentDestroyCount() const noexcept;
  int copyAssignmentReplaceCount() const noexcept;
  int copyAssignmentSelfCount() const noexcept;
  
  int moveAssignmentDestroyCount() const noexcept;
  int moveAssignmentReplaceCount() const noexcept;
  int moveAssignmentSelfCount() const noexcept;
  
  int destructorCount() const noexcept;
  
  Values currentValues() const noexcept;
  
};

} /* rsp::testutils */

#endif /* RSP_TESTUTILS_RO5COUNTER_HPP */
