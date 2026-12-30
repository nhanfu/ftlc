%:define A 1
%:if A
<%  %>  <: :>
%:endif
%:define S(x) %:x
S(a b) S(<:)
