#ifndef _VERSIONING_H_
#define _VERSIONING_H_

typedef struct
{
  int major;
  int minor;
  int revision;
  int build;
} version_t;

version_t version_new_ex(int major, int minor, int revision, int build)
{
  return (version_t){
      .major = major,
      .minor = minor,
      .revision = revision,
      .build = build,
  };
}

version_t version_new(int major, int minor, int revision)
{
  return version_new_ex(major, minor, revision, 1);
}

#define VERSION_FORMAT "v%d.%d.%d-%d"
#define VERSION_ARGS(v) (v).major, (v).minor, (v).revision, (v).build

#endif // !_VERSIONING_H_
