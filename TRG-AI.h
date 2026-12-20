#pragma once
// TRG AI tensor/autograd foundation. Header-only C++17 implementation.
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <memory>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace trg::ai {
struct TensorNode {
    std::vector<std::size_t> shape;
    std::vector<double> data;
    std::vector<double> grad;
    bool requiresGrad = false;
    std::vector<std::pair<std::shared_ptr<TensorNode>,
        std::function<void(const std::vector<double>&)>>> parents;
};

inline std::size_t elementCount(const std::vector<std::size_t>& shape) {
    if (shape.empty()) return 1;
    std::size_t count = 1;
    for (std::size_t dim : shape) {
        if (!dim || count > 100000000 / dim) throw std::runtime_error("tensor dimensions are empty or too large");
        count *= dim;
    }
    return count;
}
inline std::vector<std::size_t> strides(const std::vector<std::size_t>& shape) {
    std::vector<std::size_t> result(shape.size(), 1);
    for (std::size_t i = shape.size(); i-- > 1;) result[i - 1] = result[i] * shape[i];
    return result;
}
inline std::vector<std::size_t> broadcastShape(const std::vector<std::size_t>& a,
                                                const std::vector<std::size_t>& b) {
    const std::size_t rank = std::max(a.size(), b.size());
    std::vector<std::size_t> out(rank, 1);
    for (std::size_t i = 0; i < rank; ++i) {
        const std::size_t da = i < rank - a.size() ? 1 : a[i - (rank - a.size())];
        const std::size_t db = i < rank - b.size() ? 1 : b[i - (rank - b.size())];
        if (da != db && da != 1 && db != 1) throw std::runtime_error("tensor shapes cannot be broadcast");
        out[i] = std::max(da, db);
    }
    return out;
}
inline std::size_t broadcastIndex(std::size_t flat, const std::vector<std::size_t>& outShape,
                                  const std::vector<std::size_t>& inShape) {
    if (inShape.empty()) return 0;
    const auto os = strides(outShape), is = strides(inShape);
    const std::size_t offset = outShape.size() - inShape.size();
    std::size_t result = 0;
    for (std::size_t d = 0; d < inShape.size(); ++d) {
        const std::size_t coord = (flat / os[offset + d]) % outShape[offset + d];
        if (inShape[d] != 1) result += coord * is[d];
    }
    return result;
}

class Tensor {
    std::shared_ptr<TensorNode> node_;
    explicit Tensor(std::shared_ptr<TensorNode> node) : node_(std::move(node)) {}
    static Tensor unary(const Tensor& x, const std::function<double(double)>& f,
                        const std::function<double(double,double)>& derivative) {
        auto n = std::make_shared<TensorNode>();
        n->shape = x.node_->shape; n->requiresGrad = x.node_->requiresGrad;
        n->data.reserve(x.node_->data.size());
        for (double v : x.node_->data) n->data.push_back(f(v));
        if (n->requiresGrad) {
            auto parent = x.node_;
            n->parents.push_back({parent, [parent, derivative, input=x.node_->data](const std::vector<double>& g) {
                for (std::size_t i=0;i<g.size();++i) parent->grad[i] += g[i] * derivative(input[i], 0.0);
            }});
        }
        return Tensor(n);
    }
    static Tensor binary(const Tensor& a, const Tensor& b,
                         const std::function<double(double,double)>& f,
                         const std::function<double(double,double)>& da,
                         const std::function<double(double,double)>& db) {
        const auto shape = broadcastShape(a.node_->shape,b.node_->shape);
        const auto count = elementCount(shape);
        auto n = std::make_shared<TensorNode>(); n->shape=shape;
        n->requiresGrad=a.node_->requiresGrad||b.node_->requiresGrad;
        n->data.resize(count);
        for(std::size_t i=0;i<count;++i) {
            const double av=a.node_->data[broadcastIndex(i,shape,a.node_->shape)];
            const double bv=b.node_->data[broadcastIndex(i,shape,b.node_->shape)];
            n->data[i]=f(av,bv);
        }
        if(a.node_->requiresGrad) {
            auto p=a.node_; auto other=b.node_;
            n->parents.push_back({p,[p,other,shape,da](const std::vector<double>& g) {
                for(std::size_t i=0;i<g.size();++i) {
                    const auto pi=broadcastIndex(i,shape,p->shape), oi=broadcastIndex(i,shape,other->shape);
                    p->grad[pi]+=g[i]*da(p->data[pi],other->data[oi]);
                }
            }});
        }
        if(b.node_->requiresGrad) {
            auto p=b.node_; auto other=a.node_;
            n->parents.push_back({p,[p,other,shape,db](const std::vector<double>& g) {
                for(std::size_t i=0;i<g.size();++i) {
                    const auto pi=broadcastIndex(i,shape,p->shape), oi=broadcastIndex(i,shape,other->shape);
                    p->grad[pi]+=g[i]*db(other->data[oi],p->data[pi]);
                }
            }});
        }
        return Tensor(n);
    }
public:
    Tensor() : Tensor(std::vector<std::size_t>{}, std::vector<double>{0.0}) {}
    Tensor(std::vector<std::size_t> shape, std::vector<double> values, bool requiresGrad=false) {
        if (values.size()!=elementCount(shape)) throw std::runtime_error("tensor data count does not match shape");
        node_=std::make_shared<TensorNode>(); node_->shape=std::move(shape);
        node_->data=std::move(values); node_->grad.assign(node_->data.size(),0.0);
        node_->requiresGrad=requiresGrad;
    }
    const std::vector<std::size_t>& shape() const { return node_->shape; }
    const std::vector<double>& values() const { return node_->data; }
    const std::vector<double>& gradient() const { return node_->grad; }
    std::size_t size() const { return node_->data.size(); }
    bool requiresGrad() const { return node_->requiresGrad; }
    void zeroGrad() { std::fill(node_->grad.begin(),node_->grad.end(),0.0); }
    void backward() {
        if (!node_->requiresGrad) throw std::runtime_error("backward requires a tensor with gradients enabled");
        std::vector<std::shared_ptr<TensorNode>> order;
        std::vector<std::shared_ptr<TensorNode>> stack{node_};
        std::vector<std::shared_ptr<TensorNode>> seen;
        while(!stack.empty()) {
            auto current=stack.back(); stack.pop_back();
            if(std::find(seen.begin(),seen.end(),current)!=seen.end()) continue;
            seen.push_back(current);
            for(auto& p:current->parents) stack.push_back(p.first);
            order.push_back(current);
        }
        for (auto& item : order) std::fill(item->grad.begin(), item->grad.end(), 0.0);
        std::fill(node_->grad.begin(),node_->grad.end(),1.0);
        for(auto it=order.rbegin();it!=order.rend();++it)
            for(auto& p:(*it)->parents) p.second((*it)->grad);
    }
    static Tensor add(const Tensor&a,const Tensor&b){return binary(a,b,[](double x,double y){return x+y;},[](double,double){return 1.;},[](double,double){return 1.;});}
    static Tensor sub(const Tensor&a,const Tensor&b){return binary(a,b,[](double x,double y){return x-y;},[](double,double){return 1.;},[](double,double){return -1.;});}
    static Tensor mul(const Tensor&a,const Tensor&b){return binary(a,b,[](double x,double y){return x*y;},[](double,double y){return y;},[](double x,double){return x;});}
    static Tensor div(const Tensor&a,const Tensor&b){return binary(a,b,[](double x,double y){if(y==0)throw std::runtime_error("division by zero in tensor");return x/y;},[](double,double y){return 1./y;},[](double x,double y){return -x/(y*y);});}
    static Tensor relu(const Tensor&x){return unary(x,[](double v){return std::max(0.0,v);},[](double v,double){return v>0?1.0:0.0;});}
    static Tensor sigmoid(const Tensor&x){return unary(x,[](double v){return 1.0/(1.0+std::exp(-std::clamp(v,-60.0,60.0)));},[](double v,double){double y=1.0/(1.0+std::exp(-std::clamp(v,-60.0,60.0)));return y*(1-y);});}
    static Tensor tanh(const Tensor&x){return unary(x,[](double v){return std::tanh(v);},[](double v,double){double y=std::tanh(v);return 1-y*y;});}
    static Tensor exp(const Tensor&x){return unary(x,[](double v){return std::exp(v);},[](double v,double){return std::exp(v);});}
    static Tensor log(const Tensor&x){return unary(x,[](double v){if(v<=0)throw std::runtime_error("log requires positive tensor values");return std::log(v);},[](double v,double){return 1./v;});}
    static Tensor sum(const Tensor&x){
        double total=std::accumulate(x.node_->data.begin(),x.node_->data.end(),0.0);
        auto n=std::make_shared<TensorNode>();n->shape={};n->data={total};n->requiresGrad=x.node_->requiresGrad;
        if(n->requiresGrad){auto p=x.node_;n->parents.push_back({p,[p](const std::vector<double>&g){for(double&v:p->grad)v+=g[0];}});}
        return Tensor(n);
    }
    static Tensor mean(const Tensor&x){return div(sum(x),Tensor({}, {static_cast<double>(x.size())}));}
    static Tensor matmul(const Tensor&a,const Tensor&b){
        if(a.shape().size()!=2||b.shape().size()!=2||a.shape()[1]!=b.shape()[0])throw std::runtime_error("matmul needs compatible rank-2 tensors");
        const auto m=a.shape()[0],k=a.shape()[1],ncol=b.shape()[1];
        std::vector<double> out(m*ncol,0.0);
        for(std::size_t i=0;i<m;++i)for(std::size_t j=0;j<ncol;++j)for(std::size_t q=0;q<k;++q)out[i*ncol+j]+=a.values()[i*k+q]*b.values()[q*ncol+j];
        auto node=std::make_shared<TensorNode>();node->shape={m,ncol};node->data=std::move(out);node->requiresGrad=a.requiresGrad()||b.requiresGrad();
        if(a.requiresGrad()){auto p=a.node_;auto other=b.node_;node->parents.push_back({p,[p,other,m,k,ncol](const std::vector<double>&g){for(std::size_t i=0;i<m;++i)for(std::size_t q=0;q<k;++q)for(std::size_t j=0;j<ncol;++j)p->grad[i*k+q]+=g[i*ncol+j]*other->data[q*ncol+j];}});}
        if(b.requiresGrad()){auto p=b.node_;auto other=a.node_;node->parents.push_back({p,[p,other,m,k,ncol](const std::vector<double>&g){for(std::size_t q=0;q<k;++q)for(std::size_t j=0;j<ncol;++j)for(std::size_t i=0;i<m;++i)p->grad[q*ncol+j]+=other->data[i*k+q]*g[i*ncol+j];}});}
        return Tensor(node);
    }
    static Tensor reshape(const Tensor&x,std::vector<std::size_t> shape){
        if(elementCount(shape)!=x.size())throw std::runtime_error("reshape must preserve element count");
        auto n=std::make_shared<TensorNode>();n->shape=std::move(shape);n->data=x.node_->data;n->requiresGrad=x.requiresGrad();
        if(n->requiresGrad){auto p=x.node_;n->parents.push_back({p,[p](const std::vector<double>&g){for(std::size_t i=0;i<g.size();++i)p->grad[i]+=g[i];}});}
        return Tensor(n);
    }
    static Tensor transpose(const Tensor&x){
        if(x.shape().size()!=2)throw std::runtime_error("transpose currently requires rank 2");
        const auto r=x.shape()[0],c=x.shape()[1];std::vector<double> out(x.size());
        for(std::size_t i=0;i<r;++i)for(std::size_t j=0;j<c;++j)out[j*r+i]=x.values()[i*c+j];
        auto n=std::make_shared<TensorNode>();n->shape={c,r};n->data=std::move(out);n->requiresGrad=x.requiresGrad();
        if(n->requiresGrad){auto p=x.node_;n->parents.push_back({p,[p,r,c](const std::vector<double>&g){for(std::size_t i=0;i<r;++i)for(std::size_t j=0;j<c;++j)p->grad[i*c+j]+=g[j*r+i];}});}
        return Tensor(n);
    }
};
} // namespace trg::ai
