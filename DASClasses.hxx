#ifndef CMS_DAS_CLASSES
#define CMS_DAS_CLASSES

#include <Rtypes.h>

namespace DAS
{
    namespace Uncertainties
    {
        struct Variation
        {

            std::string group; //!< e.g. event, recjet
            std::string name;  //!< variation name (including "Up" or "Down")

            std::size_t index; //!< index in the vector where the variation factor is stored
            int bit;           //!< correlation bit

            Variation(const std::string &group, const std::string &name, size_t index = 0, int bit = 0) : group(group), name(name), index(index), bit(bit)
            {
            }
        };

        const static Variation nominal{"", "nominal"};

    }

    struct Weight
    {
        double v = 1; //!< value
        int i = 0;    //!< correlation index
        operator double() const { return v; }
        Weight &operator=(const double v)
        {
            this->v = v;
            return *this;
        }

        Weight() = default;

        ClassDefNV(Weight, 1);
    };

    using Weights = std::vector<Weight>;

    struct AbstractEvent
    {
        virtual std::string_view weight_group() const = 0;

        AbstractEvent() = default;

        virtual ~AbstractEvent() = default;
        // destructor is defined, thus we need to implement rule of five
        AbstractEvent(const AbstractEvent &) = default;
        AbstractEvent &operator=(const AbstractEvent &) = default;
        AbstractEvent(AbstractEvent &&) = default;
        AbstractEvent &operator=(AbstractEvent &&) = default;

        Weights weights; //!< e.g. cross section normalisation

        inline double Weight(const Uncertainties::Variation &v = Uncertainties::nominal) const //!< weight
        {
            if (v.group == weight_group())
            {
                const DAS::Weight &w = weights.at(v.index);
                if (w.i == v.bit)
                    return w;
            }
            return weights.front();
        }

        ClassDef(AbstractEvent, 1);
    };

    struct GenEvent : public AbstractEvent
    {
        constexpr static auto WeightVar{"GenEvtWgts"}; //< Name of gen weights in variations

        float hard_scale; //!< hard scale, corresponding to `pthat` in Pythia 8

        void clear()
        {
            hard_scale = -999; // DUMMY
            weights.clear();
        }

        // Default constructor for ROOT I/O
        GenEvent() = default;

        // This is a derived class of a pure virtual class, we need to override destructor
        ~GenEvent() override = default;
        // destructor is defined, thus we need to implement rule of five
        GenEvent(const GenEvent &) = default;
        GenEvent &operator=(const GenEvent &) = default;
        GenEvent(GenEvent &&) = default;
        GenEvent &operator=(GenEvent &&) = default;

        ClassDefOverride(GenEvent, 1);

    private:
        std::string_view weight_group() const override { return WeightVar; }
    };

}

#endif // CMS_DAS_CLASSES
