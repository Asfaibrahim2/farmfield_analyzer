#include "profiles.h"
#include <stdio.h>
#include <string.h>

void initialize_profiles(ProfileManager* m){ m->count=0; }
void add_profile(ProfileManager* m,const char* name,int s,int f){
    if(m->count>=MAX_PROFILES){ printf("Max profiles\n"); return; }
    strcpy(m->profiles[m->count].name,name);
    m->profiles[m->count].farm_size=s;
    m->profiles[m->count].num_fields=f;
    m->count++;
}
void view_profiles(const ProfileManager* m){
    for(int i=0;i<m->count;i++)
        printf("%d. %s, Size:%d, Fields:%d\n",i+1,m->profiles[i].name,m->profiles[i].farm_size,m->profiles[i].num_fields);
    if(m->count==0) printf("No profiles.\n");
}
int save_profiles_to_file(const ProfileManager* m){
    FILE* f=fopen(PROFILE_FILENAME,"w");
    if(!f) return -1;
    fprintf(f,"%d\n",m->count);
    for(int i=0;i<m->count;i++)
        fprintf(f,"%s %d %d\n",m->profiles[i].name,m->profiles[i].farm_size,m->profiles[i].num_fields);
    fclose(f);
    return 0;
}
int load_profiles_from_file(ProfileManager* m){
    FILE* f=fopen(PROFILE_FILENAME,"r");
    if(!f) return -1;
    int n; fscanf(f,"%d",&n); m->count=n;
    for(int i=0;i<n;i++) fscanf(f,"%s %d %d",m->profiles[i].name,&m->profiles[i].farm_size,&m->profiles[i].num_fields);
    fclose(f);
    return 0;
}
