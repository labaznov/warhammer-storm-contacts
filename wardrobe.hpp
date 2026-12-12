// Attachment dynamics in the moving frame of the cuirass. Input poses use metres.
namespace loadout {
using gear::Kind;
using gear::Body;

V local(F f,V point){
    V delta=point-f.o;
    return {dot(f.x,delta),dot(f.y,delta),dot(f.z,delta)};
}
constexpr double dt=1./120.;
enum Index {Chest,Pack,Left,Right,Flask,Other,Count};
using Set=array<Body,Count>;

V socket(const Motion& pose,int i){
    V arm=local(pose.body,pose.elbow[i])-local(pose.body,pose.shoulder[i]);
    return V{(2*i-1)*.298,.448,.016}+V{arm.x*.048,(arm.y+.284)*.139,arm.z*.184};
}

Set anchors(const Motion& pose){
    double high=pose.id?.295+.023*sin(pose.id*2.7):.336;
    return {{
        Body({0,.403,.002},.114,Kind::Steel,0.,0.),
        Body({0,high,-.207},.099,Kind::Steel,.073,.014),
        Body(socket(pose,0),.175,Kind::Steel,.32,.034),
        Body(socket(pose,1),.175,Kind::Steel,.32,.034),
        Body({-.231,.351+.012*sin(1.3*pose.id),-.167},.071,Kind::Brass,.93,.079),
        Body({ .231,.351+.012*sin(1.3*pose.id),-.167},.071,Kind::Brass,.93,.079)
    }};
}

double overlaps(const Set& kit){
    double deepest=0.;
    for(int i=1;i<Count;i++)for(int j=0;j<i;j++)
        deepest=max(deepest,kit[i].radius+kit[j].radius-len(kit[i].center-kit[j].center));
    return deepest;
}

// A finite history keeps a render at time t independent of prior frame requests.
struct Outfit {
    Set pieces,previous;
    double initial=0.,gap=0.;
    array<V,Count> velocity{};
    void advance(const Motion& pose,double acceleration){
        auto next=anchors(pose);
        initial=overlaps(next); // compare with the raw, unsolved mount pose
        auto strap=gear::matter(Kind::Leather);
        for(int i=1;i<Count;i++){
            auto& part=next[i];
            auto material=gear::matter(part.kind);
            double rate=(i>=Flask?16.:45.)/sqrt(material.mass+.21);
            double damp=(i>=Flask?1.08:1.55)+.18*strap.friction;
            V inertia=Y*(-acceleration*part.mobility*.29);
            V force=(part.anchor-pieces[i].center)*(rate*rate)-velocity[i]*(damp*rate)+inertia;
            velocity[i]=velocity[i]+force*dt;
            V relative=pieces[i].center+velocity[i]*dt-part.anchor;
            part.center=part.anchor+relative*min(1.,part.travel/max(.000001,len(relative)));
        }
        for(int pass=0;pass<6;pass++){
            for(int i=1;i<Count;i++)for(int j=0;j<i;j++)gear::resolve(next[j],next[i]);
        }
        gap=overlaps(next);
        for(int i=1;i<Count;i++){
            auto& part=next[i];
            V actual=(part.center-pieces[i].center)*(1./dt);
            V reaction=actual-velocity[i];
            double bounce=gear::matter(part.kind).restitution;
            velocity[i]=actual+reaction*bounce;
        }
        previous=pieces;
        pieces=next;
    }
    Outfit(const Motion& pose):pieces(anchors(Motion(pose.t-48.*dt,pose.id))),previous(pieces){
        double past=Motion(pose.t-49.*dt,pose.id).pelvis.o.y;
        double height=Motion(pose.t-48.*dt,pose.id).pelvis.o.y;
        for(int k=47;k>=0;k--){
            Motion sample(pose.t-k*dt,pose.id);
            double y=sample.pelvis.o.y;
            advance(sample,clamp((y-2.*height+past)/(dt*dt),-19.,19.));
            past=height;
            height=y;
        }
    }
};

// Fitted hard points and their preceding positions in today's torso coordinates.
struct Wardrobe {
    Outfit fit;
    F body,pack,cap[2],flask[2],former[Count];
    bool hood=false,shawl=false;
    mutable double fold=0.,trail=0.;
    Wardrobe(const Motion& pose):fit(pose),body(pose.body){
        auto& kit=fit.pieces;
        pack=body.at(kit[Pack].center).rz(pose.id?.076*cos(pose.id*3.1):0.);
        for(int i=0;i<2;i++){
            double k=2*i-1.;
            V link=kit[Flask+i].center;
            F shell=body.at(kit[Left+i].center);
            cap[i]=shell.ry(k*.197).rz(k*.257).rx(1.37*(shell.o.z-pose.shoulder[i].z));
            V delta=link-kit[Flask+i].anchor;
            flask[i]=body.at(link).rz(k*.104+delta.x*3.).rx(-delta.z*4.6);
            former[Left+i]=cap[i];
            former[Flask+i]=flask[i];
        }
        former[Pack]=pack;
        for(int i=1;i<Count;i++)former[i].o=body(fit.previous[i].center);
    }
    V collar(V p,int side)const{
        V point=gear::press(p,cap[side],former[Left+side],{.186,.191,.213},Kind::Wool,dt,.011);
        fold=max(fold,len(point-p));
        return point;
    }
    V cape(V p,int side,int id)const{
        V point=gear::press(p,pack,former[Pack],{.234,.279,.17},Kind::Canvas,dt,.014);
        point=gear::press(point,flask[side],former[Flask+side],{.079,.103,.071},Kind::Wool,dt,.008);
        // Upper louvre housing under the two top clasps. Its shield stands
        // proud of the pack cloth, leaving a compressed strip under load.
        if(!id)point=gear::press(point,pack.at({0,.094,-.081}),
            former[Pack].at({0,.094,-.081}),{.215,.153,.102},Kind::Wool,dt,.014);
        if(!id)point=gear::press(point,cap[side],former[Left+side],{.181,.19,.207},Kind::Wool,dt,.009);
        trail=max(trail,len(point-p));
        return point;
    }
};
}
