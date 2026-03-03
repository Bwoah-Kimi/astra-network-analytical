/******************************************************************************
This source code is licensed under the MIT license found in the
LICENSE file in the root directory of this source tree.
*******************************************************************************/

#pragma once

#include "../common/Type.h"
#include "BasicTopology.h"
#include "Topology.h"
#include <memory>

using namespace NetworkAnalytical;

namespace NetworkAnalyticalCongestionUnaware {

/**
 * MultiDimTopology implements multi-dimensional network topologies
 * which can be constructed by stacking up multiple BasicTopology instances.
 */
class MultiDimTopology : public Topology {
  public:
    /**
     * Constructor.
     */
    MultiDimTopology() noexcept;

    /**
     * Implement the send method of Topology.
     */
    [[nodiscard]] EventTime send(DeviceId src, DeviceId dest, ChunkSize chunk_size) const noexcept override;
    
    /**
     * Defines a multi-dimensional address.
     */
    using MultiDimAddress = std::vector<int>;

    /**
     * Translate a flat NPU ID to a multi-dimensional address.
     *
     * @param npu_id NPU ID to translate
     * @return multi-dimensional address
     */
    [[nodiscard]] MultiDimAddress translate_address(DeviceId npu_id) const noexcept;

    /**
     * Given two multi-dimensional addresses, find the dimension to transfer a chunk.
     *
     * @param src_address multi-dimensional address of the src NPU
     * @param dest_address multi-dimensional address of the dest NPU
     * @return dimension to transfer the chunk
     */
    [[nodiscard]] int get_dim_to_transfer(const MultiDimAddress& src_address,
                                          const MultiDimAddress& dest_address) const noexcept;

    /**
     * Add a dimension to the multi-dimensional topology.
     *
     * @param topology BasicTopology instance to be added.
     */
    void append_dimension(std::unique_ptr<BasicTopology> basic_topology) noexcept;

  private:
    /// list of topology per dimension
    std::vector<std::unique_ptr<BasicTopology>> topology_per_dim;
};
} // namespace NetworkAnalyticalCongestionUnaware
