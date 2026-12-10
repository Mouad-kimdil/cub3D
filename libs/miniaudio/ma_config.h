/* Shared miniaudio options: only the low-level device API is used,
 * the mixing and sound generation are done by the game itself. */
#ifndef MA_CONFIG_H
# define MA_CONFIG_H
# define MA_NO_DECODING
# define MA_NO_ENCODING
# define MA_NO_RESOURCE_MANAGER
# define MA_NO_NODE_GRAPH
# define MA_NO_ENGINE
# define MA_NO_GENERATION
#endif
