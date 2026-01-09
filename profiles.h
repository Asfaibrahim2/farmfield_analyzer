#ifndef PROFILES_H
#define PROFILES_H
#define MAX_PROFILES 50
#define PROFILE_FILENAME "profiles.txt"

typedef struct{
    char name[50];
    int farm_size;
    int num_fields;
} FarmerProfile;

typedef struct{
    FarmerProfile profiles[MAX_PROFILES];
    int count;
} ProfileManager;

void initialize_profiles(ProfileManager* manager);
void add_profile(ProfileManager* manager,const char* name,int farm_size,int num_fields);
void view_profiles(const ProfileManager* manager);
int save_profiles_to_file(const ProfileManager* manager);
int load_profiles_from_file(ProfileManager* manager);
#endif
