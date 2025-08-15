
# How to Build

- Native:
`make`

- WebGL:
`emmake make WEBGL=1` (emmake passes environment variables or something... `make WEBGL=1` can't find all the variables it needs)

# To Do
- Most important
  - Seeds
  - Multiple different noise maps; temperature, moisture, height, ...
  - Flickering shadows; LOD might help / maybe turn off shadows at a far distance
  - Fog; make loaded area appear spherical
- Less important
  - Better atmosphere
  - Level of detail
  - Physics
